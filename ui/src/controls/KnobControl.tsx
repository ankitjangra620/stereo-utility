import { ControlCell } from "../components/ControlCell";
import { RotaryKnob } from "../components/RotaryKnob";
import { useJuceSlider } from "../juce/useJuceSlider";
import type { KnobSpec } from "../parameters";

// A knob connected to a number parameter. Gain, Balance and Width all use this one component;
// they differ only in their spec (see parameters.ts).
export function KnobControl({ spec }: { spec: KnobSpec }) {
  const slider = useJuceSlider(spec.id);
  const { start, end, name } = slider.properties;

  // The plugin describes the parameter (name, range) a moment after the page loads.
  // Until then there is no scale to draw.
  const hasRange = name !== "";
  const range = { start, end, toNormalised: slider.toNormalised };
  const readout = spec.format(slider.value, range);

  return (
    <ControlCell label={spec.label} readout={readout}>
      <RotaryKnob
        ariaLabel={spec.label}
        valueText={readout}
        normalised={slider.normalised}
        onChange={slider.setNormalised}
        onReset={() => slider.setNormalised(slider.toNormalised(spec.defaultValue))}
        onGestureStart={slider.beginGesture}
        onGestureEnd={slider.endGesture}
        detent={hasRange && spec.detentValue !== undefined ? slider.toNormalised(spec.detentValue) : undefined}
        ticks={hasRange ? spec.ticks(range) : []}
        bipolar={spec.bipolar}
        minLabel={spec.minLabel}
        maxLabel={spec.maxLabel}
      />
    </ControlCell>
  );
}
