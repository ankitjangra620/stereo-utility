import type { KnobTick } from "./components/RotaryKnob";
import { evenTicks } from "./components/ticks";

// What each control looks like and how it reads out. The IDs must match
// source/parameters/ParameterIds.h. The ranges, the default values and the names of
// the choices are not repeated here: the plugin sends them to the page.

// The plugin's name, as shown in the header. Keep it the same as PRODUCT_NAME in CMakeLists.txt.
export const PLUGIN_NAME = "Ankits VST1";

const MINUS = "\u2212";
const INFINITY = "\u221E";

// What a knob learns about its parameter's range once the plugin has sent it.
export type KnobRange = {
  start: number;
  end: number;
  toNormalised: (value: number) => number;
};

// A control that is a knob: a number between a minimum and a maximum.
export type KnobSpec = {
  id: string;
  label: string;
  // The real value that a double-click returns to.
  defaultValue: number;
  // The real value where the knob catches and clicks, if there is a natural "unchanged" setting.
  detentValue?: number;
  // Light the ring from the middle instead of from the start.
  bipolar?: boolean;
  minLabel: string;
  maxLabel: string;
  ticks: (range: KnobRange) => KnobTick[];
  format: (value: number, range: KnobRange) => string;
};

// A control that is a knob with a few fixed positions (a choice list).
export type SelectorSpec = {
  id: string;
  label: string;
  ariaLabel: string;
  defaultIndex: number;
};

// An on/off switch.
export type SwitchSpec = {
  id: string;
  label: string;
  offText: string;
  onText: string;
};

// Balance and Width both have their "unchanged" setting in the middle of the knob's travel.
const CENTRED_TICKS = evenTicks(10, 0.5);

const TICK_EVERY_DB = 6;
const MAJOR_EVERY_DB = 12;

function gainTicks({ start, end, toNormalised }: KnobRange): KnobTick[] {
  const ticks: KnobTick[] = [];

  for (let db = Math.ceil(start / TICK_EVERY_DB) * TICK_EVERY_DB; db <= end; db += TICK_EVERY_DB) {
    ticks.push({
      position: toNormalised(db),
      kind: db === 0 ? "unity" : db % MAJOR_EVERY_DB === 0 ? "major" : "minor",
    });
  }

  return ticks;
}

function formatGain(value: number, { start }: KnobRange): string {
  if (value <= start) return `${MINUS}${INFINITY} dB`; // the bottom of the range means silence
  if (value > 0.05) return `+${value.toFixed(1)} dB`;
  if (value < -0.05) return `${MINUS}${Math.abs(value).toFixed(1)} dB`;
  return "0.0 dB";
}

function formatBalance(value: number): string {
  if (value === 0) return "Centre";
  return value < 0 ? `L ${Math.abs(value)}` : `R ${value}`;
}

export const GAIN: KnobSpec = {
  id: "gain",
  label: "Gain",
  defaultValue: 0,
  detentValue: 0,
  minLabel: `${MINUS}${INFINITY}`,
  maxLabel: "+12",
  ticks: gainTicks,
  format: formatGain,
};

export const BALANCE: KnobSpec = {
  id: "balance",
  label: "Balance",
  defaultValue: 0,
  detentValue: 0,
  bipolar: true,
  minLabel: "L",
  maxLabel: "R",
  ticks: () => CENTRED_TICKS,
  format: formatBalance,
};

export const WIDTH: KnobSpec = {
  id: "width",
  label: "Width",
  defaultValue: 100,
  detentValue: 100,
  minLabel: "0",
  maxLabel: "200",
  ticks: () => CENTRED_TICKS,
  format: (value) => `${Math.round(value)} %`,
};

export const POLARITY: SelectorSpec = {
  id: "polarity",
  label: "Polarity",
  ariaLabel: "Invert polarity",
  defaultIndex: 0,
};

export const MUTE: SwitchSpec = {
  id: "mute",
  label: "Mute",
  offText: "Live",
  onText: "Muted",
};
