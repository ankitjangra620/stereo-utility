#pragma once

#include "SmoothedParameter.h"

// Makes the sound quieter or louder. Both channels change by the same amount.
class GainStage
{
public:
    void prepare (double sampleRate, float gainDb);
    void update (float gainDb);
    void process (juce::AudioBuffer<float>& buffer);

private:
    // The bottom of the range means silence, not "very quiet".
    static float toGain (float gainDb);

    SmoothedParameter gain;
};
