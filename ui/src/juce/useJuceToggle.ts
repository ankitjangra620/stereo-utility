import { useMemo } from "react";
import * as Juce from "@juce-framework/webview";
import { useJuceParameter } from "./useJuceParameter";

// Connects a React component to an on/off parameter on the C++ side.
// The identifier is the parameter's ID (see parameters.ts).
export function useJuceToggle(identifier: string) {
  const state = useMemo(() => Juce.getToggleState(identifier), [identifier]);
  const rerender = useJuceParameter(state);

  return {
    value: state.getValue(),
    setValue: (value: boolean) => {
      state.setValue(value);
      rerender();
    },
  };
}
