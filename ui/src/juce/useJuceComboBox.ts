import { useMemo } from "react";
import * as Juce from "@juce-framework/webview";
import { useJuceParameter } from "./useJuceParameter";

// Connects a React component to a choice-list parameter on the C++ side.
// The identifier is the parameter's ID (see parameters.ts).
export function useJuceComboBox(identifier: string) {
  const state = useMemo(() => Juce.getComboBoxState(identifier), [identifier]);
  const rerender = useJuceParameter(state);

  return {
    // The names of the options. They come from the plugin, so they are written only once, in C++.
    choices: state.properties.choices,
    // The number of the chosen option, counting from 0.
    index: Math.max(0, state.getChoiceIndex()),
    setIndex: (index: number) => {
      state.setChoiceIndex(index);
      rerender();
    },
  };
}
