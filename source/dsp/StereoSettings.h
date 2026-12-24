#pragma once

#include "parameters/ParameterSpecs.h"

// Which channel has its wave flipped upside down.
// The order must match ParameterSpecs::polarityOptions.
enum class Polarity
{
    normal = 0,
    left = 1,
    right = 2,
    both = 3
};

// The value of every control, as plain numbers. The audio code works with this and
// knows nothing about the host or the parameter tree. Defaults come from the parameter table.
struct StereoSettings
{
    float gainDb = ParameterSpecs::gain.defaultValue;
    float balancePercent = ParameterSpecs::balance.defaultValue;
    float widthPercent = ParameterSpecs::width.defaultValue;
    bool muted = ParameterSpecs::mute.defaultValue;
    Polarity polarity = static_cast<Polarity> (ParameterSpecs::polarity.defaultIndex);
};
