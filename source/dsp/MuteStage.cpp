#include "MuteStage.h"

void MuteStage::prepare (double sampleRate, bool muted)
{
    gain.prepare (sampleRate, toGain (muted), rampSeconds);
}

void MuteStage::update (bool muted)
{
    gain.setTarget (toGain (muted));
}

void MuteStage::process (juce::AudioBuffer<float>& buffer)
{
    gain.applyTo (buffer);
}
