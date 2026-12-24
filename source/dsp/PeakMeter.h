#pragma once

#include <array>
#include <atomic>
#include <juce_audio_basics/juce_audio_basics.h>

// The loudest sample on each channel, for the level meter in the UI.
// The audio thread writes with update(), the UI thread reads with take(). No locks.
class PeakMeter
{
public:
    // Call for every block, on the audio thread.
    void update (const juce::AudioBuffer<float>& buffer) noexcept;

    // The loudest sample (0 = silence, 1 = full scale) on channel 0 or 1 since the last call.
    // Meant for a single reader.
    float take (int channel) noexcept;

private:
    std::array<std::atomic<float>, 2> peaks {};
};
