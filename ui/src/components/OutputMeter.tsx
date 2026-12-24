import { useEffect, useRef } from "react";

type Backend = {
  addEventListener(eventId: string, callback: (payload: unknown) => void): unknown;
  removeEventListener(token: unknown): void;
};

const MIN_DB = -60;
const MAX_DB = 6;
const FALL_DB_PER_SECOND = 24;
const HOLD_MS = 1200;

const toDb = (gain: number) => (gain > 0 ? Math.max(MIN_DB, 20 * Math.log10(gain)) : MIN_DB);
const toPercent = (db: number) => ((Math.min(MAX_DB, db) - MIN_DB) / (MAX_DB - MIN_DB)) * 100;

// The level really leaving the plugin, left and right. The bars are written straight to the DOM,
// because they move 30 times a second and nothing else needs to re-render.
export function OutputMeter() {
  const root = useRef<HTMLDivElement>(null);

  useEffect(() => {
    const backend = (window as unknown as { __JUCE__: { backend: Backend } }).__JUCE__.backend;
    const rows = Array.from(root.current!.querySelectorAll<HTMLElement>(".meter-row"));
    const channels = rows.map(() => ({ level: MIN_DB, hold: MIN_DB, heldAt: 0 }));
    let last = performance.now();

    const token = backend.addEventListener("levels", (payload) => {
      const peaks = payload as number[];
      const now = performance.now();
      const fall = (FALL_DB_PER_SECOND * (now - last)) / 1000;
      last = now;

      channels.forEach((channel, index) => {
        const db = toDb(peaks[index] ?? 0);
        // Jumps up at once, falls slowly, so short peaks can be seen.
        channel.level = Math.max(db, channel.level - fall, MIN_DB);

        if (db >= channel.hold || now - channel.heldAt > HOLD_MS) {
          channel.hold = db;
          channel.heldAt = now;
        }

        const row = rows[index];
        row.style.setProperty("--level", `${toPercent(channel.level)}%`);
        row.style.setProperty("--hold", `${toPercent(channel.hold)}%`);
        // Stays lit until the meter is clicked.
        if ((peaks[index] ?? 0) > 1) row.dataset.clipped = "true";
      });
    });

    return () => backend.removeEventListener(token);
  }, []);

  const clearClips = () => root.current!.querySelectorAll<HTMLElement>(".meter-row").forEach((row) => delete row.dataset.clipped);

  return (
    <div className="meter" ref={root} onClick={clearClips} aria-label="Output level" role="group" title="Click to clear clip lights">
      {["L", "R"].map((name) => (
        <div className="meter-row" key={name}>
          <span className="meter-name">{name}</span>
          <span className="meter-track">
            <span className="meter-fill" />
            <span className="meter-hold" />
          </span>
          <span className="meter-clip" />
        </div>
      ))}
    </div>
  );
}
