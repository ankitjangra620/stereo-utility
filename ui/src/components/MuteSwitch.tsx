import { haptic } from "../haptics";

type MuteSwitchProps = {
  label: string;
  checked: boolean;
  onChange: (checked: boolean) => void;
};

// A sliding switch. Its track glows red while the plugin is muted.
export function MuteSwitch({ label, checked, onChange }: MuteSwitchProps) {
  return (
    <button
      type="button"
      className="switch"
      role="switch"
      aria-checked={checked}
      aria-label={label}
      onClick={() => {
        haptic("generic");
        onChange(!checked);
      }}
    >
      <span className="switch-thumb" aria-hidden="true" />
    </button>
  );
}
