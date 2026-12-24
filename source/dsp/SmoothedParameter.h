#pragma once

#include <juce_audio_basics/juce_audio_basics.h>

// A value that glides to its new setting instead of jumping, so turning a control does not click.
// Every stage uses this: no stage has its own gliding code.
class SmoothedParameter
{
public:
    static constexpr double defaultRampSeconds = 0.02;

    // Starts at `initial`, so playback does not fade in from nothing.
    void prepare (double sampleRate, float initial, double rampSeconds = defaultRampSeconds)
    {
        value.reset (sampleRate, rampSeconds);
        value.setCurrentAndTargetValue (initial);
    }

    void setTarget (float target) noexcept { value.setTargetValue (target); }
    float getTarget() const noexcept { return value.getTargetValue(); }
    bool isSmoothing() const noexcept { return value.isSmoothing(); }

    // The value for the next sample. Call it once per sample.
    float next() noexcept { return value.getNextValue(); }

    // Moves forward without using the values (for a block that is not processed).
    void skip (int numSamples) noexcept { value.skip (numSamples); }

    // Multiplies every channel of the buffer by the gliding value.
    void applyTo (juce::AudioBuffer<float>& buffer) noexcept { value.applyGain (buffer, buffer.getNumSamples()); }

    // Multiplies one channel by the gliding value.
    void applyTo (float* samples, int numSamples) noexcept { value.applyGain (samples, numSamples); }

private:
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> value;
};
