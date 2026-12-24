#pragma once

#include "dsp/StereoSettings.h"
#include <juce_audio_processors/juce_audio_processors.h>

// Reads the current value of every parameter into a StereoSettings.
// Safe to call on the audio thread: it only reads atomic values.
class ParameterReader
{
public:
    explicit ParameterReader (juce::AudioProcessorValueTreeState& state);

    StereoSettings read() const noexcept;

private:
    std::atomic<float>* gain;
    std::atomic<float>* balance;
    std::atomic<float>* width;
    std::atomic<float>* mute;
    std::atomic<float>* polarity;
};
