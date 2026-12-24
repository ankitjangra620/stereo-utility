#pragma once

#include "ParameterIds.h"
#include <array>
#include <span>

// One table that describes every parameter: its name, range and default.
// The parameter layout, the audio code, the UI bridge and the tests all read from here,
// so a range or a default is never typed twice.
namespace ParameterSpecs
{
    // A number (a knob or slider).
    struct FloatSpec
    {
        const char* id;
        const char* name;
        float min;
        float max;
        float step;
        float defaultValue;
        const char* unit;
    };

    // An on/off switch.
    struct ToggleSpec
    {
        const char* id;
        const char* name;
        bool defaultValue;
    };

    // One choice out of a short list.
    struct ChoiceSpec
    {
        const char* id;
        const char* name;
        std::span<const char* const> options;
        int defaultIndex;
    };

    inline constexpr FloatSpec gain { ParameterIds::gain, "Gain", -60.0f, 12.0f, 0.1f, 0.0f, "dB" };
    inline constexpr FloatSpec balance { ParameterIds::balance, "Balance", -100.0f, 100.0f, 1.0f, 0.0f, "" };
    inline constexpr FloatSpec width { ParameterIds::width, "Width", 0.0f, 200.0f, 1.0f, 100.0f, "%" };

    inline constexpr ToggleSpec mute { ParameterIds::mute, "Mute", false };

    // The order here must match the Polarity enum in dsp/StereoSettings.h.
    inline constexpr std::array<const char*, 4> polarityOptions { "Normal", "Left", "Right", "Both" };
    inline constexpr ChoiceSpec polarity { ParameterIds::polarity, "Polarity", polarityOptions, 0 };

    // Every parameter of each kind. Code that handles "all parameters" loops over these.
    inline constexpr std::array floatSpecs { gain, balance, width };
    inline constexpr std::array toggleSpecs { mute };
    inline constexpr std::array choiceSpecs { polarity };
}
