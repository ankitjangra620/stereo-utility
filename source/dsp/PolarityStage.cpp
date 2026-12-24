#include "PolarityStage.h"

namespace
{
    float leftSign (Polarity polarity)
    {
        return polarity == Polarity::left || polarity == Polarity::both ? -1.0f : 1.0f;
    }

    float rightSign (Polarity polarity)
    {
        return polarity == Polarity::right || polarity == Polarity::both ? -1.0f : 1.0f;
    }
}

void PolarityStage::prepare (double sampleRate, Polarity polarity)
{
    left.prepare (sampleRate, leftSign (polarity));
    right.prepare (sampleRate, rightSign (polarity));
}

void PolarityStage::update (Polarity polarity)
{
    left.setTarget (leftSign (polarity));
    right.setTarget (rightSign (polarity));
}

void PolarityStage::process (juce::AudioBuffer<float>& buffer)
{
    const auto numSamples = buffer.getNumSamples();

    if (buffer.getNumChannels() > 0)
        left.applyTo (buffer.getWritePointer (0), numSamples);

    if (buffer.getNumChannels() > 1)
        right.applyTo (buffer.getWritePointer (1), numSamples);
}
