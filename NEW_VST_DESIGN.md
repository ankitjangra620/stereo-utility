# Stereo Utility: design

A small, clean utility plugin: gain, balance, width, mute and polarity flip on a stereo signal.
It is the second plugin we build while learning, and it extends the gain plugin already in this repo.

## Goal

- Learn several parameters of different kinds (number, on/off, choice list).
- Learn per-channel processing and a little stereo maths (mid/side).
- Learn how React controls map onto C++ parameters (sliders, toggles, choice lists).
- Finish with something genuinely useful on a mix bus or a single track.

Not a goal for version 1: metering, presets, oversampling, a custom look beyond the gain knob's style.

## Parameters

Parameter IDs are saved in DAW projects. Once released they never change.

| ID | Name | Kind | Range / values | Default | Notes |
|---|---|---|---|---|---|
| `gain` | Gain | Float | -60 to +12 dB, step 0.1 | 0 dB | Already built. At the minimum it means silence. |
| `balance` | Balance | Float | -100 (left) to +100 (right) | 0 | Centre leaves both channels alone. |
| `width` | Width | Float | 0 to 200 % | 100 % | 0 % is mono, 100 % is unchanged, 200 % is extra wide. |
| `mute` | Mute | Bool | off / on | off | Fades out and in quickly, so it does not click. |
| `polarity` | Polarity | Choice | Normal, Invert left, Invert right, Invert both | Normal | Flips the sign of the samples. |

## Signal chain

Order matters, so it is fixed:

```
input -> polarity -> width (mid/side) -> balance -> gain -> mute -> output
```

1. **Polarity:** multiply the chosen channel(s) by -1.
2. **Width:** convert to mid/side, scale the side, convert back.
   - `mid = (L + R) / 2`
   - `side = (L - R) / 2 * width`
   - `L = mid + side`, `R = mid - side`
3. **Balance:** the side you move away from gets quieter, the other side is untouched.
   - `p` in -1 to +1
   - `leftGain = min(1, 1 - p)`, `rightGain = min(1, 1 + p)`
4. **Gain:** multiply both channels by the gain (dB converted to a multiplier).
5. **Mute:** multiply by 0 (smoothed), after everything else.

Gain, balance, width and mute are smoothed over about 20 ms (mute about 5 ms) so changes do not click.

## Behaviour we will test

Each rule becomes a test before the code is written.

- Defaults leave the audio exactly unchanged.
- Mute on gives silence. Mute off again restores the signal.
- Polarity "Invert left" flips only the left channel. "Invert both" flips both.
- Width 0 % makes left and right identical. Width 100 % changes nothing.
- Balance fully left silences the right channel and keeps the left. Fully right does the opposite.
- Gain behaves as it already does (the tests in `tests/Gain.cpp`).
- Saved state restores every parameter.
- A mono input (one channel) does not crash and is handled sensibly.

## UI

All in React, in the same web view. One column, same dark style as the gain knob.

| Control | React component | JUCE side |
|---|---|---|
| Gain | Knob (exists) | `WebSliderRelay` "gain" |
| Balance | Horizontal slider, centre marked | `WebSliderRelay` "balance" |
| Width | Horizontal slider with 100 % marked | `WebSliderRelay` "width" |
| Mute | Toggle button | `WebToggleButtonRelay` "mute" |
| Polarity | Four-option selector | `WebComboBoxRelay` "polarity" |

New hooks needed: `useJuceToggle`, `useJuceComboBox` (next to the existing `useJuceSlider`).
The window will grow taller than 360 x 440.

## Build plan

Each step is one small, finished piece: test first, then the code, then check it by ear.

1. **Mute** (bool parameter, first non-slider control, a toggle in React).
2. **Polarity** (choice parameter, a selector in React).
3. **Balance** (second slider, per-channel gain).
4. **Width** (mid/side maths).
5. **Tidy the UI** (layout, labels, keyboard use).
6. **Check in a real DAW** (automation, saving and reloading a project).

## Decisions to make

- [ ] Plugin name (currently "Pamplejuce Demo").
- [ ] Balance law: simple (as above) or constant-power pan.
- [ ] Should "mono" be its own switch, or is width 0 % enough?
- [ ] Work on a new branch (suggested name: `stereo-utility`), after committing the web UI work.

## Notes

(Add what we learn here.)
