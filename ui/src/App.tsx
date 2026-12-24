import { OutputMeter } from "./components/OutputMeter";
import { StereoImage } from "./components/StereoImage";
import { KnobControl } from "./controls/KnobControl";
import { SelectorControl } from "./controls/SelectorControl";
import { SwitchControl } from "./controls/SwitchControl";
import { isBrowserPreview } from "./juce/mockJuce";
import { useJuceSlider } from "./juce/useJuceSlider";
import { BALANCE, GAIN, MUTE, PLUGIN_NAME, POLARITY, WIDTH } from "./parameters";

// Two overlapping circles: the left and right channels.
function Logo() {
  return (
    <svg className="logo" width="30" height="24" viewBox="0 0 30 24" aria-hidden="true">
      <circle className="logo-left" cx="10" cy="12" r="8" />
      <circle className="logo-right" cx="20" cy="12" r="8" />
    </svg>
  );
}

// Layout only. Each control looks after itself and talks to the plugin on its own.
export default function App() {
  // The stereo picture shows the Balance and Width settings, so it reads the same parameters.
  const balance = useJuceSlider(BALANCE.id).value;
  const width = useJuceSlider(WIDTH.id).value;

  return (
    <main className="plugin">
      <header className="header">
        <div className="brand">
          <Logo />
          <span className="brand-name">{PLUGIN_NAME}</span>
        </div>
        <span className="chip">
          <span className="chip-dot" aria-hidden="true" />
          {isBrowserPreview ? "Browser preview" : "Connected"}
        </span>
      </header>

      <section className="display" aria-label="Stereo image and output level">
        <StereoImage balance={balance} width={width} />
        <OutputMeter />
      </section>

      <section className="panel" aria-label="Controls">
        <KnobControl spec={GAIN} />
        <KnobControl spec={BALANCE} />
        <KnobControl spec={WIDTH} />
        <SelectorControl spec={POLARITY} />
        <SwitchControl spec={MUTE} />
      </section>

      {isBrowserPreview && <p className="footnote">Browser preview: not connected to the audio.</p>}
    </main>
  );
}
