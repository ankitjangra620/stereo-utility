#pragma once

#include "SmoothedParameter.h"
#include "StereoSettings.h"

// Flips the wave of the chosen channel(s) upside down (every sample is multiplied by -1).
// The flip is a quick glide through zero rather than an instant jump, so it does not click.
class PolarityStage
{
public:
    void prepare (double sampleRate, Polarity polarity);
    void update (Polarity polarity);
    void process (juce::AudioBuffer<float>& buffer);

private:
    SmoothedParameter left;
    SmoothedParameter right;
};
