#pragma once

#include "SmoothedParameter.h"

// Turns the sound off (silence) and back on. It fades quickly, so it does not click.
class MuteStage
{
public:
    void prepare (double sampleRate, bool muted);
    void update (bool muted);
    void process (juce::AudioBuffer<float>& buffer);

private:
    // Shorter than the other stages: a mute should feel instant.
    static constexpr double rampSeconds = 0.005;

    static float toGain (bool muted) { return muted ? 0.0f : 1.0f; }

    SmoothedParameter gain;
};
