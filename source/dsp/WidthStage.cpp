#include "WidthStage.h"

void WidthStage::prepare (double sampleRate, float widthPercent)
{
    factor.prepare (sampleRate, toFactor (widthPercent));
}

void WidthStage::update (float widthPercent)
{
    factor.setTarget (toFactor (widthPercent));
}

void WidthStage::process (juce::AudioBuffer<float>& buffer)
{
    const auto numSamples = buffer.getNumSamples();

    if (buffer.getNumChannels() < 2)
    {
        factor.skip (numSamples);
        return;
    }

    // At 100 % the maths would give the same signal back with tiny rounding errors,
    // so leave it exactly as it is.
    if (! factor.isSmoothing() && juce::exactlyEqual (factor.getTarget(), 1.0f))
        return;

    auto* left = buffer.getWritePointer (0);
    auto* right = buffer.getWritePointer (1);

    for (int i = 0; i < numSamples; ++i)
    {
        const auto mid = (left[i] + right[i]) * 0.5f;
        const auto side = (left[i] - right[i]) * 0.5f * factor.next();

        left[i] = mid + side;
        right[i] = mid - side;
    }
}
