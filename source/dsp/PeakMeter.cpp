#include "PeakMeter.h"

void PeakMeter::update (const juce::AudioBuffer<float>& buffer) noexcept
{
    const auto numChannels = buffer.getNumChannels();

    if (numChannels == 0)
        return;

    for (size_t index = 0; index < peaks.size(); ++index)
    {
        // A mono signal shows the same level on both bars.
        const auto channel = juce::jmin (static_cast<int> (index), numChannels - 1);
        const auto peak = buffer.getMagnitude (channel, 0, buffer.getNumSamples());

        auto held = peaks[index].load (std::memory_order_relaxed);

        while (peak > held && ! peaks[index].compare_exchange_weak (held, peak, std::memory_order_relaxed))
        {
        }
    }
}

float PeakMeter::take (int channel) noexcept
{
    jassert (channel == 0 || channel == 1);
    return peaks[static_cast<size_t> (channel)].exchange (0.0f, std::memory_order_relaxed);
}
