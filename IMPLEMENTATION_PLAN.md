# Stereo Utility: features

What each control does, in plain words. The technical design (ranges, maths, signal order) is in
[NEW_VST_DESIGN.md](NEW_VST_DESIGN.md).

## 1. Gain

Makes the sound quieter or louder.

- Turn it down to reduce the loudness.
- Turn it up to increase the loudness.
- Both the left and the right channel change by the same amount.

## 2. Balance

Sets the balance between the left and the right channel of the audio.

- In the middle, both channels are equal.
- Turn it towards the left: the right channel gets quieter, the left stays as it is.
- Turn it towards the right: the left channel gets quieter, the right stays as it is.

## 3. Width

Sets how wide the sound is, that is, how far apart the left and the right channel feel.

- Narrow: the two channels get closer together. At the minimum they are the same (mono).
- Original: the sound is unchanged.
- Wide: the two channels are pushed further apart.

## 4. Polarity

Flips (reverses) the wave of a channel upside down. Four options:

| Option | What happens |
|---|---|
| Normal | Nothing is reversed |
| Left | The left channel is reversed |
| Right | The right channel is reversed |
| Both | Both channels are reversed |

## 5. Mute

A switch that turns the sound off and on.

- On: the sound goes to zero (silence).
- Off: the sound comes back to its normal level.
- The change is a very short fade, so it does not click.

## Build order

1. Mute
2. Polarity
3. Balance
4. Width

Gain is already done.

# Folder structure

Goal: modular, and no repeated code. Each folder has one job, and each piece of knowledge lives in exactly one place.
CMake already finds every `.cpp` and `.h` under `source/` and `tests/`, so new files need no build changes.

Tags: **(exists)** is in the repo now, **(move)** exists but moves here, **(new)** to be created.

## C++ backend: `source/` (done)

```
source/
├── PluginProcessor.h / .cpp        (exists) Thin. Owns the parameters, the chain and the meter, and connects them.
├── PluginEditor.h / .cpp           (exists) Thin. Hosts the web view, the haptics and the meter timer.
├── Haptics.h / .mm                 (exists) Trackpad taps on macOS.
│
├── parameters/                     What the plugin exposes to the host and the UI
│   ├── ParameterIds.h              The ID strings. The only place they are written in C++.
│   ├── ParameterSpecs.h            One table: ID, name, range, default for every parameter.
│   ├── ParameterLayout.h / .cpp    Builds the parameter tree from the table.
│   └── ParameterReader.h / .cpp    Reads the current values into a StereoSettings (safe on the audio thread).
│
├── dsp/                            The sound. Plain numbers in, audio out. No plugin or UI classes.
│   ├── StereoSettings.h            The value of every control as plain numbers, and the Polarity choices.
│   ├── SmoothedParameter.h         One shared helper for gliding changes (no clicks). Used by every stage.
│   ├── PolarityStage.h / .cpp
│   ├── WidthStage.h / .cpp
│   ├── BalanceStage.h / .cpp
│   ├── GainStage.h / .cpp
│   ├── MuteStage.h / .cpp
│   ├── StereoChain.h / .cpp        Runs the stages in the fixed order. The only place the order is written.
│   └── PeakMeter.h / .cpp          The loudest sample per channel, for the level meter.
│
└── editor/                         The web view
    ├── UiBridge.h / .cpp           Creates the relays and attachments from the same parameter table.
    └── UiResources.h / .cpp        Serves the embedded UI files.
```

Every stage has the same three functions: `prepare` (sample rate and the starting value), `update` (the new value) and `process` (change the buffer).

## React frontend: `ui/src/` (done, except the CSS split)

```
ui/src/
├── main.tsx
├── App.tsx                         Layout only. No logic.
├── parameters.ts                   One table: ID, label, default, tick marks, how to read out the value.
├── haptics.ts                      Trackpad taps (macOS).
│
├── juce/                           Everything that talks to the plugin
│   ├── mockJuce.ts                 The fake plugin for browser tabs. Table-driven, covers all five parameters.
│   ├── useJuceParameter.ts         Shared base: redraw when the plugin changes the parameter.
│   ├── useJuceSlider.ts            Numbers.
│   ├── useJuceToggle.ts            On/off.
│   └── useJuceComboBox.ts          Choice lists. The option names come from the plugin.
│
├── components/                     How things look. No knowledge of JUCE.
│   ├── RotaryKnob.tsx
│   ├── ControlCell.tsx
│   ├── MuteSwitch.tsx
│   ├── StereoImage.tsx
│   ├── OutputMeter.tsx
│   └── ticks.ts
│
├── controls/                       Connect a component to a parameter: one file per kind
│   ├── KnobControl.tsx             Gain, Balance and Width all use this, configured from parameters.ts.
│   ├── SelectorControl.tsx         Polarity.
│   └── SwitchControl.tsx           Mute.
│
└── index.css                       Still one file. Splitting it into tokens, layout, knob and switch is not done yet.
```

## Tests: `tests/` (done)

```
tests/
├── Catch2Main.cpp                  (exists)
├── PluginBasics.cpp                (exists)
├── Levels.cpp                      (exists) The meter.
├── helpers/
│   ├── test_helpers.h              (exists)
│   └── AudioTestHelpers.h          Make a block, set a parameter, read a parameter, run the plugin. Shared by every test file.
├── parameters/ParameterTests.cpp   Loops over the table: ranges, defaults, options, one parameter per row.
├── dsp/
│   ├── GainStageTests.cpp
│   ├── MuteStageTests.cpp
│   ├── PolarityStageTests.cpp
│   ├── BalanceStageTests.cpp
│   ├── WidthStageTests.cpp
│   └── StereoChainTests.cpp        The stages together, and the order (width before balance).
└── StateTests.cpp                  Every parameter is saved and restored.
```

The old `Gain.cpp` was split up: its helpers went to `AudioTestHelpers.h`, its gain tests to `GainStageTests.cpp`, its save test to `StateTests.cpp`.

## Rules that stop repetition

1. **One parameter table.** The C++ layout, the UI bridge and the tests all read `ParameterSpecs.h`. Ranges and defaults are never typed twice in C++. On the React side, `parameters.ts` is the only place IDs and labels are written.
2. **One smoothing helper.** No stage writes its own gliding code.
3. **One set of test helpers.** The helpers now inside `Gain.cpp` move to `AudioTestHelpers.h`.
4. **One shared hook base** for sliders, toggles and choice lists.
5. **One knob control,** configured by data. Gain, Balance and Width are not three separate components.
6. **Layers only look downwards.** `dsp/` does not know the UI. `components/` do not know JUCE. `PluginProcessor` and `PluginEditor` only connect modules.
7. **Order lives in one place:** `StereoChain`.

## What a new parameter costs

Four places, and nothing is copied:

| Where | What |
|---|---|
| `parameters/ParameterSpecs.h` | One table row |
| `dsp/` | One stage file, or a change to an existing stage |
| `tests/dsp/` | One test file |
| `ui/src/parameters.ts` | One table row |

## Housekeeping

- Done: `CMakeLists.txt` puts `source/` on the include path (any file can write `#include "dsp/GainStage.h"`) and `tests/` on the tests' include path (`#include <helpers/AudioTestHelpers.h>`).
- Done: all five controls are connected to the plugin. The React files are in the folders above.
- Still to do: split `index.css`, and check everything by ear in a DAW.
