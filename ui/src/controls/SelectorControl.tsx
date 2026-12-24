import { ControlCell } from "../components/ControlCell";
import { RotaryKnob } from "../components/RotaryKnob";
import type { KnobTick } from "../components/RotaryKnob";
import { useJuceComboBox } from "../juce/useJuceComboBox";
import type { SelectorSpec } from "../parameters";

// A knob that clicks between the options of a choice-list parameter (Polarity).
// The names of the options come from the plugin.
export function SelectorControl({ spec }: { spec: SelectorSpec }) {
  const combo = useJuceComboBox(spec.id);

  const count = combo.choices.length;
  const lastPosition = Math.max(count - 1, 1);
  const text = combo.choices[combo.index] ?? "";

  // One mark for each option.
  const ticks: KnobTick[] = combo.choices.map((_, index) => ({ position: index / lastPosition, kind: "major" }));

  return (
    <ControlCell label={spec.label} readout={text}>
      <RotaryKnob
        ariaLabel={spec.ariaLabel}
        valueText={text}
        normalised={count > 1 ? combo.index / (count - 1) : 0}
        onChange={(normalised) => count > 1 && combo.setIndex(Math.round(normalised * (count - 1)))}
        onReset={() => combo.setIndex(spec.defaultIndex)}
        ticks={ticks}
        steps={count > 1 ? count : undefined}
      />
    </ControlCell>
  );
}
