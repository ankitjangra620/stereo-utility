import { useRef, useState } from "react";
import type { CSSProperties, KeyboardEvent, PointerEvent } from "react";
import { KnobHeadless } from "react-knob-headless";
import { haptic } from "../haptics";

export type KnobTick = {
  // Where the mark sits along the knob's travel, from 0 (fully left) to 1 (fully right).
  position: number;
  kind?: "minor" | "major" | "unity";
};

type RotaryKnobProps = {
  // Used by screen readers. The visible label lives in ControlCell.
  ariaLabel: string;
  valueText: string;
  // Position along the travel, from 0 to 1.
  normalised: number;
  onChange: (normalised: number) => void;
  // Called on double-click.
  onReset: () => void;
  // Wrap a drag so the host records one gesture, not hundreds of small edits.
  onGestureStart?: () => void;
  onGestureEnd?: () => void;
  ticks: KnobTick[];
  // Light the ring from the middle (for balance) instead of from the start.
  bipolar?: boolean;
  // The "unchanged" position. A drag catches there, and you feel and see it.
  detent?: number;
  // If set, the knob clicks between this many fixed positions (a selector).
  steps?: number;
  // Small captions printed under the two ends of the scale.
  minLabel?: string;
  maxLabel?: string;
};

// The knob turns from 7 o'clock to 5 o'clock. Angles are in degrees, clockwise from 12 o'clock.
const START_ANGLE = -135;
const END_ANGLE = 135;

const SIZE = 112;
const CENTER = SIZE / 2;
const RING_RADIUS = 44;
const TICK_RADIUS = 50;

const PIXELS_FOR_FULL_TRAVEL = 200;
const PIXELS_FOR_FULL_TRAVEL_STEPPED = 140;
const FINE_ADJUST_FACTOR = 0.2;
// How far either side of the detent a drag still catches.
const DETENT_WINDOW = 0.012;

const clamp01 = (value: number) => Math.min(1, Math.max(0, value));

function pointOnCircle(angleDegrees: number, radius: number) {
  const radians = ((angleDegrees - 90) * Math.PI) / 180;
  return {
    x: CENTER + radius * Math.cos(radians),
    y: CENTER + radius * Math.sin(radians),
  };
}

function arcPath(fromAngle: number, toAngle: number, radius: number) {
  const from = pointOnCircle(fromAngle, radius);
  const to = pointOnCircle(toAngle, radius);
  const largeArc = toAngle - fromAngle > 180 ? 1 : 0;
  return `M ${from.x} ${from.y} A ${radius} ${radius} 0 ${largeArc} 1 ${to.x} ${to.y}`;
}

export function RotaryKnob({
  ariaLabel,
  valueText,
  normalised,
  onChange,
  onReset,
  onGestureStart,
  onGestureEnd,
  ticks,
  bipolar = false,
  detent,
  steps,
  minLabel,
  maxLabel,
}: RotaryKnobProps) {
  // 0 means a normal knob. Otherwise it is the number of fixed positions of a selector.
  const stepCount = steps !== undefined && steps > 1 ? steps : 0;
  const isStepped = stepCount > 0;

  // While dragging, the knob keeps its own unrounded position. The parameter snaps to its own
  // steps, and building on the snapped value would swallow small (fine-adjust) movements.
  const [dragPosition, setDragPosition] = useState<number | null>(null);
  const [fine, setFine] = useState(false);
  const lastSent = useRef(normalised);
  const pulseRef = useRef<HTMLSpanElement>(null);
  const bodyRef = useRef<HTMLDivElement>(null);
  if (dragPosition === null) lastSent.current = normalised;

  // Feel and show the moments that matter: a new selector step, an end stop, the detent.
  const giveFeedback = (from: number, to: number) => {
    if (from === to) return;

    const atEnd = to === 0 || to === 1;
    const crossedDetent = detent !== undefined && from !== detent && (to === detent || (from - detent) * (to - detent) < 0);

    if (crossedDetent) {
      haptic("alignment");
      pulseRef.current?.animate(
        [
          { opacity: 0.9, transform: "scale(0.85)" },
          { opacity: 0, transform: "scale(1.15)" },
        ],
        { duration: 320, easing: "ease-out" },
      );
    } else if (atEnd || isStepped) {
      haptic("levelChange");
      if (atEnd && !window.matchMedia("(prefers-reduced-motion: reduce)").matches) {
        bodyRef.current?.animate(
          [{ translate: "0" }, { translate: `${to === 1 ? 3 : -3}px` }, { translate: "0" }],
          { duration: 160 },
        );
      }
    }
  };

  // A selector snaps to its fixed positions. A normal knob passes the value straight through.
  const setValue = (value: number) => {
    const clamped = clamp01(value);
    const next = isStepped ? Math.round(clamped * (stepCount - 1)) / (stepCount - 1) : clamped;
    giveFeedback(lastSent.current, next);
    lastSent.current = next;
    onChange(next);
  };

  const onDrag = (position: number) => {
    setDragPosition(position);
    const caught = !fine && detent !== undefined && Math.abs(position - detent) < DETENT_WINDOW;
    setValue(caught ? detent : position);
  };

  const angle = START_ANGLE + normalised * (END_ANGLE - START_ANGLE);

  // The lit part of the ring runs between the starting point and the pointer.
  const litStart = bipolar ? 0 : START_ANGLE;
  const litFrom = Math.min(litStart, angle);
  const litTo = Math.max(litStart, angle);
  const isLit = litTo - litFrom > 0.5;

  const onPointerDown = (event: PointerEvent<HTMLDivElement>) => {
    event.currentTarget.setPointerCapture(event.pointerId);
    setFine(event.shiftKey);
    setDragPosition(normalised);
    onGestureStart?.();
  };

  const onPointerUp = () => {
    if (dragPosition === null) return;
    setDragPosition(null);
    onGestureEnd?.();
  };

  const onDoubleClick = () => {
    onGestureStart?.();
    if (detent !== undefined) giveFeedback(lastSent.current, detent);
    onReset();
    onGestureEnd?.();
  };

  const onKeyDown = (event: KeyboardEvent<HTMLDivElement>) => {
    const step = isStepped ? 1 / (stepCount - 1) : event.shiftKey ? 0.002 : 0.01;
    let next: number;

    if (event.key === "ArrowUp" || event.key === "ArrowRight") next = normalised + step;
    else if (event.key === "ArrowDown" || event.key === "ArrowLeft") next = normalised - step;
    else if (event.key === "Home") next = 0;
    else if (event.key === "End") next = 1;
    else return;

    event.preventDefault();
    onGestureStart?.();
    setValue(next);
    onGestureEnd?.();
  };

  return (
    <KnobHeadless
      ref={bodyRef}
      className={dragPosition === null ? "knob" : "knob knob-active"}
      includeIntoTabOrder
      aria-label={ariaLabel}
      valueRaw={dragPosition ?? normalised}
      valueMin={0}
      valueMax={1}
      valueRawRoundFn={(value) => Number(value.toFixed(3))}
      valueRawDisplayFn={() => valueText}
      onValueRawChange={onDrag}
      dragSensitivity={
        (fine ? FINE_ADJUST_FACTOR : 1) / (isStepped ? PIXELS_FOR_FULL_TRAVEL_STEPPED : PIXELS_FOR_FULL_TRAVEL)
      }
      style={{ "--angle": `${angle}deg` } as CSSProperties}
      onPointerDown={onPointerDown}
      onPointerMove={(event) => setFine(event.shiftKey)}
      onPointerUp={onPointerUp}
      onPointerCancel={onPointerUp}
      onDoubleClick={onDoubleClick}
      onKeyDown={onKeyDown}
    >
      <svg className="knob-scale" width={SIZE} height={SIZE} viewBox={`0 0 ${SIZE} ${SIZE}`} aria-hidden="true">
        {ticks.map((tick, index) => {
          const tickAngle = START_ANGLE + tick.position * (END_ANGLE - START_ANGLE);
          const length = tick.kind === "minor" || tick.kind === undefined ? 3 : 5;
          const inner = pointOnCircle(tickAngle, TICK_RADIUS);
          const outer = pointOnCircle(tickAngle, TICK_RADIUS + length);
          return (
            <line
              key={index}
              className={`k-tick k-tick-${tick.kind ?? "minor"}`}
              x1={inner.x}
              y1={inner.y}
              x2={outer.x}
              y2={outer.y}
            />
          );
        })}
        <path className="k-groove" d={arcPath(START_ANGLE, END_ANGLE, RING_RADIUS)} />
        {isLit && <path className="k-lit" d={arcPath(litFrom, litTo, RING_RADIUS)} />}
      </svg>

      <span className="knob-pulse" ref={pulseRef} aria-hidden="true" />
      <div className="knob-skirt" />
      <div className="knob-cap" />
      <div className="knob-pointer" />

      {minLabel && <span className="knob-end knob-end-min">{minLabel}</span>}
      {maxLabel && <span className="knob-end knob-end-max">{maxLabel}</span>}
    </KnobHeadless>
  );
}
