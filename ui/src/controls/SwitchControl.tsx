import { ControlCell } from "../components/ControlCell";
import { MuteSwitch } from "../components/MuteSwitch";
import { useJuceToggle } from "../juce/useJuceToggle";
import type { SwitchSpec } from "../parameters";

// A switch connected to an on/off parameter (Mute).
export function SwitchControl({ spec }: { spec: SwitchSpec }) {
  const toggle = useJuceToggle(spec.id);

  return (
    <ControlCell
      label={spec.label}
      readout={toggle.value ? spec.onText : spec.offText}
      tone={toggle.value ? "danger" : "normal"}
    >
      <MuteSwitch label={spec.label} checked={toggle.value} onChange={toggle.setValue} />
    </ControlCell>
  );
}
