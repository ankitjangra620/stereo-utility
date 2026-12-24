import { useEffect, useReducer } from "react";

type Listeners = {
  addListener(listener: () => void): number;
  removeListener(id: number): void;
};

// What every parameter state from JUCE has in common: two events.
type ParameterState = {
  valueChangedEvent: Listeners;
  propertiesChangedEvent: Listeners;
};

// The shared base of useJuceSlider, useJuceToggle and useJuceComboBox.
//
// It redraws the component whenever the plugin changes the parameter's value (automation,
// loading a preset) or sends its description (name, range, choices) for the first time.
// It returns a function that redraws by hand. The hooks call it right after they set a value,
// because in a browser tab there is no plugin to send the change back.
export function useJuceParameter(state: ParameterState): () => void {
  const [, rerender] = useReducer((count: number) => count + 1, 0);

  useEffect(() => {
    const valueListener = state.valueChangedEvent.addListener(rerender);
    const propertiesListener = state.propertiesChangedEvent.addListener(rerender);

    return () => {
      state.valueChangedEvent.removeListener(valueListener);
      state.propertiesChangedEvent.removeListener(propertiesListener);
    };
  }, [state]);

  return rerender;
}
