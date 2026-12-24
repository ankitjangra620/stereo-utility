import type { KnobTick } from "./RotaryKnob";

// Evenly spaced marks from one end of the knob to the other (intervals + 1 marks).
// The ends are drawn longer, and one position can be highlighted as the "unchanged" setting.
export function evenTicks(intervals: number, unityPosition?: number): KnobTick[] {
  const ticks: KnobTick[] = [];

  for (let index = 0; index <= intervals; index++) {
    const position = index / intervals;
    const isUnity = unityPosition !== undefined && Math.abs(position - unityPosition) < 1e-6;
    const isEnd = index === 0 || index === intervals;
    ticks.push({ position, kind: isUnity ? "unity" : isEnd ? "major" : "minor" });
  }

  return ticks;
}
