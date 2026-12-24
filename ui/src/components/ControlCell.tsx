import type { ReactNode } from "react";

type ControlCellProps = {
  label: string;
  // The value shown in the little display under the control.
  readout: string;
  tone?: "normal" | "danger";
  children: ReactNode;
};

// One column of the control panel: the control, its name, and its current value.
export function ControlCell({ label, readout, tone = "normal", children }: ControlCellProps) {
  return (
    <div className="cell">
      <div className="cell-control">{children}</div>
      <span className="cell-label">{label}</span>
      <output className={`cell-readout cell-readout-${tone}`}>{readout}</output>
    </div>
  );
}
