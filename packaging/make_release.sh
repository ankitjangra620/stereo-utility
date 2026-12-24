#!/usr/bin/env bash
# Makes the macOS release files from a finished Release build.
#
#   cmake --preset release
#   cmake --build --preset release
#   packaging/make_release.sh
#
# It writes to release/ :
#   <Name>-<version>-macOS.pkg          one installer: VST3, AU, CLAP and the Standalone app
#   <Name>-<version>-macOS-<format>.zip one zip per format, for people who copy files by hand
#   SHA256SUMS.txt                      checksums, so a download can be verified
#
# The files are NOT signed or notarized. That is fine for sharing with a few people who can
# bypass the macOS warning by hand. Signing needs an Apple Developer account (see the CI workflow).
#
# Names (PROJECT_NAME, PRODUCT_NAME, BUNDLE_ID) are read from CMakeLists.txt, and the version
# from the VERSION file, so there is one place to change them.

set -euo pipefail

cd "$(dirname "$0")/.."

BUILD_DIR="${1:-Builds-release}"

cmake_value() { sed -n "s/^set($1 \"\(.*\)\")/\1/p" CMakeLists.txt | head -1; }

PROJECT_NAME="$(cmake_value PROJECT_NAME)"
PRODUCT_NAME="$(cmake_value PRODUCT_NAME)"
BUNDLE_ID="$(cmake_value BUNDLE_ID)"
VERSION="$(tr -d '[:space:]' < VERSION)"

ARTEFACTS="$BUILD_DIR/${PROJECT_NAME}_artefacts/Release"
NAME="${PROJECT_NAME}-${VERSION}-macOS"
OUT="release"

VST3="$ARTEFACTS/VST3/$PRODUCT_NAME.vst3"
AU="$ARTEFACTS/AU/$PRODUCT_NAME.component"
CLAP="$ARTEFACTS/CLAP/$PRODUCT_NAME.clap"
APP="$ARTEFACTS/Standalone/$PRODUCT_NAME.app"

for item in "$VST3" "$AU" "$CLAP" "$APP"; do
    if [ ! -e "$item" ]; then
        echo "Missing: $item" >&2
        echo "Build the Release version first:  cmake --preset release && cmake --build --preset release" >&2
        exit 1
    fi
done

STAGE="$(mktemp -d)"
trap 'rm -rf "$STAGE"' EXIT

rm -rf "$OUT"
mkdir -p "$OUT"

echo "Making release files for $PRODUCT_NAME $VERSION"
echo "Architectures: $(lipo -archs "$VST3/Contents/MacOS/$PRODUCT_NAME")"

# --- One zip per format. ditto keeps the bundle structure intact (plain zip can break bundles).
zip_format() { ditto -c -k --keepParent "$1" "$OUT/${NAME}-$2.zip"; }
zip_format "$VST3" VST3
zip_format "$AU" AU
zip_format "$CLAP" CLAP
zip_format "$APP" Standalone

# --- One installer. First a small package for each format, then one installer that offers them.
pkg_format()
{
    # $1 what to install, $2 the format's name, $3 where it goes
    pkgbuild --identifier "$BUNDLE_ID.$2.pkg" --version "$VERSION" --component "$1" \
             --install-location "$3" "$STAGE/$PRODUCT_NAME.$2.pkg" > /dev/null
}
pkg_format "$AU" au "/Library/Audio/Plug-Ins/Components"
pkg_format "$VST3" vst3 "/Library/Audio/Plug-Ins/VST3"
pkg_format "$CLAP" clap "/Library/Audio/Plug-Ins/CLAP"

# The Standalone app needs a setting so it is always installed in /Applications.
pkgbuild --analyze --root "$(dirname "$APP")" "$STAGE/standalone.plist" > /dev/null
plutil -replace BundleIsRelocatable -bool NO "$STAGE/standalone.plist"
pkgbuild --identifier "$BUNDLE_ID.app.pkg" --version "$VERSION" --root "$(dirname "$APP")" \
         --component-plist "$STAGE/standalone.plist" --install-location "/Applications" \
         "$STAGE/$PRODUCT_NAME.app.pkg" > /dev/null

# Fill the product name, bundle ID and version into the installer's layout file.
PRODUCT_NAME="$PRODUCT_NAME" BUNDLE_ID="$BUNDLE_ID" VERSION="$VERSION" python3 - > "$STAGE/distribution.xml" <<'PY'
import os, string

text = open("packaging/distribution.xml.template").read()
values = {key: os.environ[key] for key in ("PRODUCT_NAME", "BUNDLE_ID", "VERSION")}
text = string.Template(text).substitute(values)

# The template names a background picture. If the project has none, leave that line out.
if not os.path.exists("packaging/resources/background.png"):
    text = "\n".join(line for line in text.splitlines() if "<background" not in line)

print(text)
PY

productbuild --distribution "$STAGE/distribution.xml" --resources packaging/resources \
             --package-path "$STAGE" "$OUT/$NAME.pkg" > /dev/null

# --- Checksums.
(cd "$OUT" && shasum -a 256 -- *.pkg *.zip > SHA256SUMS.txt)

echo
echo "Done. Files in $OUT/:"
ls -lh "$OUT" | sed '1d' | awk '{ printf "  %-6s %s\n", $5, $9 }'
echo
echo "These files are not signed. On another Mac, macOS will warn before opening the installer."
