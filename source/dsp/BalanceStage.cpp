#include "BalanceStage.h"

void BalanceStage::prepare (double sampleRate, float balancePercent)
{
    position.prepare (sampleRate, toPosition (balancePercent));
}

void BalanceStage::update (float balancePercent)
{
    position.setTarget (toPosition (balancePercent));
}

void BalanceStage::process (juce::AudioBuffer<float>& buffer)
{
    const auto numSamples = buffer.getNumSamples();

    if (buffer.getNumChannels() < 2)
    {
        position.skip (numSamples);
        return;
    }

    auto* left = buffer.getWritePointer (0);
    auto* right = buffer.getWritePointer (1);

    for (int i = 0; i < numSamples; ++i)
    {
        const auto p = position.next();

        left[i] *= juce::jmin (1.0f, 1.0f - p);
        right[i] *= juce::jmin (1.0f, 1.0f + p);
    }
}
