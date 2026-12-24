# Ankits VST1

A stereo utility plugin for your DAW. Five controls on one panel: **gain, balance, width, polarity and mute**, with a stereo-image display and a live level meter.

**Formats:** VST3, AU, CLAP and a Standalone app. **Platform:** macOS (Apple Silicon and Intel). **Version:** 0.1.0, a first beta.

## Features

| Control | What it does |
|---|---|
| **Gain** | Makes the sound quieter or louder, from silence (the bottom of the range) up to +12 dB. Both channels change by the same amount. |
| **Balance** | Moves the balance between the left and the right channel. Turning towards one side makes the other side quieter. |
| **Width** | Sets how wide the stereo picture is. 0 % is mono, 100 % leaves the sound exactly as it is, and 200 % is extra wide. |
| **Polarity** | Flips the wave of one or both channels upside down: Normal, Left, Right or Both. Useful for fixing phase problems between microphones. |
| **Mute** | A switch that turns the sound off and back on. It fades in a few milliseconds, so it does not click. |

Also:

- **Smooth changes.** Every control glides to its new value, so turning a knob does not click.
- **A stereo-image display** that shows what Balance and Width do, and **a level meter** for the left and right output.
- **Studio-style knobs.** Drag up or down to turn, hold Shift for fine control, double-click to reset, or use the arrow keys. On a Force Touch trackpad you feel a tap when a knob snaps to its centre position.
- **Controls the host can see.** Every control is a host parameter, and its value is saved with your project.

## Download

Get the files from the [Releases page](../../releases). Pick one:

| File | What it is |
|---|---|
| `AnkitsVST1-0.1.0-macOS.pkg` | **The installer. Use this one if you are unsure.** It installs VST3, AU, CLAP and the Standalone app. |
| `AnkitsVST1-0.1.0-macOS-VST3.zip` | The VST3 plugin only (most DAWs) |
| `AnkitsVST1-0.1.0-macOS-AU.zip` | The AU plugin only (Logic, GarageBand) |
| `AnkitsVST1-0.1.0-macOS-CLAP.zip` | The CLAP plugin only |
| `AnkitsVST1-0.1.0-macOS-Standalone.zip` | The Standalone app, which runs without a DAW |
| `SHA256SUMS.txt` | Checksums, to check that a download is intact |

The files contain code for both Apple Silicon and Intel Macs. They are built to run on macOS 10.14 or newer, but have only been tried on a recent version of macOS.

## Install

**With the installer:**

1. Open `AnkitsVST1-0.1.0-macOS.pkg` and follow the steps. You can untick the formats you do not need.
2. Start your DAW and rescan plugins if it does not find the plugin on its own. It is listed as **Ankits VST1**.

The installer puts the files here:

| Format | Location |
|---|---|
| VST3 | `/Library/Audio/Plug-Ins/VST3` |
| AU | `/Library/Audio/Plug-Ins/Components` |
| CLAP | `/Library/Audio/Plug-Ins/CLAP` |
| Standalone app | `/Applications` |

**By hand:** unzip the file you want and copy it into the matching folder from the table, or into the same path inside your own `~/Library`.

### macOS will warn about this download

This beta is **not signed or notarized**, so macOS Gatekeeper blocks it the first time. To open it anyway:

- **The installer:** right-click the `.pkg` and choose **Open**, then confirm. Or open **System Settings → Privacy & Security** and click **Open Anyway**.
- **A zip you unpacked by hand:** run this once, with the path of the file you unpacked:

  ```bash
  xattr -dr com.apple.quarantine "/Library/Audio/Plug-Ins/VST3/Ankits VST1.vst3"
  ```

### Using the Standalone app

Open **Options → Audio/MIDI Settings** and choose your input and output. macOS asks for microphone permission the first time, because that is how apps get audio input. To process the sound of other apps (a browser, a music player), route it through a loopback device such as [BlackHole](https://github.com/ExistentialAudio/BlackHole) and choose that as the input.

## Status

This is a **first beta**. It is built and tested with automated tests and in the Standalone app. It has **not yet been verified in a range of DAWs**, so please report anything odd.

Known limits:

- macOS only for now. Windows and Linux are not supported yet: nothing has been built or tried there, and there is no download.
- Not signed or notarized (see above).
- The manufacturer name and the plugin IDs are still the template's placeholders, and will change before a wider release.

## Build from source

You need CMake 3.25 or newer, Ninja, Node 18 or newer, and Xcode's command line tools.

```bash
git clone --recurse-submodules https://github.com/ankitjangra620/stereo-utility.git
cd stereo-utility

cmake --workflow --preset debug      # configure, build and run the tests
```

CMake also builds the web UI (`ui/`) for you, with `npm`. To make the release files:

```bash
cmake --preset release               # universal build for Apple Silicon and Intel
cmake --build --preset release
./packaging/make_release.sh          # writes the installer and zips to release/
```

### How it is organised

| Folder | What is in it |
|---|---|
| `source/parameters/` | One table describing every parameter: name, range and default |
| `source/dsp/` | The sound: one small stage per effect, and the chain that runs them in order |
| `source/editor/` | The web view that shows the interface |
| `ui/` | The interface, written in React with Vite |
| `tests/` | Automated tests for each stage, the parameters and the saved state |
| `packaging/` | Installer resources and the release script |

More detail is in [`IMPLEMENTATION_PLAN.md`](IMPLEMENTATION_PLAN.md) and [`NEW_VST_DESIGN.md`](NEW_VST_DESIGN.md).

## Licence

Copyright (C) 2026 Ankit Jangra.

**Ankits VST1 is free software under the [GNU Affero General Public License, version 3](LICENSE) (AGPLv3).** You may use, study, change and share it under those terms. If you distribute it or a modified version, you must also make the complete source code available under the same licence. The source for every release is in this repository, at the release's tag.

It is licensed this way because it is built with [JUCE](https://juce.com), which is available under the AGPLv3 or a paid commercial licence. This project uses JUCE under the AGPLv3.

### Credits

Built from the [Pamplejuce](https://github.com/sudara/pamplejuce) template (MIT), with [JUCE](https://juce.com), [Catch2](https://github.com/catchorg/Catch2), [React](https://react.dev) and [Vite](https://vite.dev). The licences of these and the other parts are listed in [`THIRD_PARTY_LICENSES.md`](THIRD_PARTY_LICENSES.md).
