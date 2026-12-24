import { useMemo } from "react";
import * as Juce from "@juce-framework/webview";
import { useJuceParameter } from "./useJuceParameter";

const clamp01 = (value: number) => Math.min(1, Math.max(0, value));

// Connects a React component to a number parameter on the C++ side.
// The identifier is the parameter's ID (see parameters.ts).
export function useJuceSlider(identifier: string) {
  const state = useMemo(() => Juce.getSliderState(identifier), [identifier]);
  const rerender = useJuceParameter(state);

  const { start, end, skew } = state.properties;

  return {
    properties: state.properties,
    // The real value, for example -6.0 (dB).
    value: state.getScaledValue(),
    // The value as 0 to 1 along the knob's travel.
    normalised: clamp01(state.getNormalisedValue()),
    setNormalised: (normalised: number) => {
      state.setNormalisedValue(clamp01(normalised));
      rerender();
    },
    // Convert a real value to a position on the knob (accounts for the parameter's skew).
    toNormalised: (value: number) => clamp01(Math.pow((value - start) / (end - start), skew)),
    // Call these around a drag so the host records one automation gesture, not hundreds of edits.
    beginGesture: () => state.sliderDragStarted(),
    endGesture: () => state.sliderDragEnded(),
  };
}
