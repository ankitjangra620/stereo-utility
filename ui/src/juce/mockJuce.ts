// Lets the UI run in a normal browser tab (npm run dev, then open the URL in Chrome or Safari).
//
// Inside the plugin, JUCE defines window.__JUCE__ before the page loads and this file does nothing.
// In a plain browser it is undefined, so we install a small stand-in that behaves like the five
// parameters in the C++ plugin. Import this file before anything that imports
// @juce-framework/webview, because that package reads window.__JUCE__ as soon as it loads.

type JuceWindow = Window & {
  __JUCE__?: unknown;
};

type BackendLike = {
  emitByBackend(eventId: string, json: string): void;
};

export const isBrowserPreview = typeof (window as JuceWindow).__JUCE__ === "undefined";

type SliderProperties = {
  start: number;
  end: number;
  skew: number;
  name: string;
  label: string;
  numSteps: number;
  interval: number;
  parameterIndex: number;
};

type MockControl =
  | { kind: "slider"; id: string; properties: SliderProperties; value: number }
  | { kind: "toggle"; id: string; properties: { name: string; parameterIndex: number }; value: boolean }
  | { kind: "combo"; id: string; properties: { name: string; parameterIndex: number; choices: string[] }; value: number };

// How JUCE names the events of each kind of control.
const EVENT_PREFIX = { slider: "__juce__slider", toggle: "__juce__toggle", combo: "__juce__comboBox" } as const;

function slider(index: number, id: string, name: string, label: string, start: number, end: number, interval: number, value: number): MockControl {
  const numSteps = Math.round((end - start) / interval) + 1;
  return { kind: "slider", id, value, properties: { start, end, skew: 1, name, label, numSteps, interval, parameterIndex: index } };
}

if (isBrowserPreview) {
  // The same IDs, ranges and defaults as source/parameters/ParameterSpecs.h.
  const controls: MockControl[] = [
    slider(0, "gain", "Gain", "dB", -60, 12, 0.1, 0),
    slider(1, "balance", "Balance", "", -100, 100, 1, 0),
    slider(2, "width", "Width", "%", 0, 200, 1, 100),
    { kind: "toggle", id: "mute", value: false, properties: { name: "Mute", parameterIndex: 3 } },
    { kind: "combo", id: "polarity", value: 0, properties: { name: "Polarity", parameterIndex: 4, choices: ["Normal", "Left", "Right", "Both"] } },
  ];

  const idsOf = (kind: MockControl["kind"]) => controls.filter((control) => control.kind === kind).map((control) => control.id);
  const numberOf = (id: string) => Number(controls.find((control) => control.id === id)?.value ?? 0);
  const boolOf = (id: string) => Boolean(controls.find((control) => control.id === id)?.value);

  const sendToPage = (eventId: string, payload: unknown) => {
    const juce = (window as JuceWindow).__JUCE__ as unknown as { backend?: BackendLike };
    juce.backend?.emitByBackend(eventId, JSON.stringify(payload));
  };

  Object.assign(window, {
    __JUCE__: {
      initialisationData: {
        __juce__platform: ["browser"],
        __juce__functions: [],
        __juce__registeredGlobalEventIds: [],
        __juce__sliders: idsOf("slider"),
        __juce__toggles: idsOf("toggle"),
        __juce__comboBoxes: idsOf("combo"),
      },
      // The page calls this to talk to the plugin.
      postMessage(message: string) {
        const { eventId, payload } = JSON.parse(message) as {
          eventId: string;
          payload: { eventType?: string; value?: number | boolean };
        };

        const control = controls.find((candidate) => EVENT_PREFIX[candidate.kind] + candidate.id === eventId);
        if (!control) return;

        if (payload.eventType === "requestInitialUpdate") {
          // Like the real plugin: first the description, then the current value.
          setTimeout(() => {
            sendToPage(eventId, { eventType: "propertiesChanged", ...control.properties });
            sendToPage(eventId, { eventType: "valueChanged", value: control.value });
          }, 0);
        } else if (payload.eventType === "valueChanged" && payload.value !== undefined) {
          (control as { value: number | boolean }).value = payload.value;
        }
      },
    },
  });

  // No audio in a browser tab, so feed the meter a made-up signal that follows the controls.
  setInterval(() => {
    const gainDb = numberOf("gain");
    const gain = gainDb <= -60 ? 0 : Math.pow(10, gainDb / 20);
    const position = numberOf("balance") / 100;
    const live = boolOf("mute") ? 0 : 1;
    const wobble = () => 0.3 + 0.25 * Math.random();

    sendToPage("levels", [gain * live * Math.min(1, 1 - position) * wobble(), gain * live * Math.min(1, 1 + position) * wobble()]);
  }, 33);
}
