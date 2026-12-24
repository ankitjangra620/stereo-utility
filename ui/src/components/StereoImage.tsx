import type { CSSProperties } from "react";

type StereoImageProps = {
  // -100 (left) to +100 (right)
  balance: number;
  // 0 (mono) to 200 (extra wide), 100 is unchanged
  width: number;
};

// A picture of what the Balance and Width settings do to the stereo image.
// It shows the settings, not the audio: the bar gets wider with Width and slides with Balance.
export function StereoImage({ balance, width }: StereoImageProps) {
  // Both are fractions of the display's width. The limits keep the bar inside the display.
  const offset = (balance / 100) * 0.2;
  const half = Math.max(0.008, (width / 200) * 0.3);

  const style = { "--offset": offset, "--half": half } as CSSProperties;

  return (
    <div className="image" style={style} role="img" aria-label="Stereo image preview">
      <span className="image-side image-side-left">L</span>
      <span className="image-side image-side-right">R</span>
      <span className="image-centre" />
      <span className="image-bar" />
    </div>
  );
}
