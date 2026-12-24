#include "GainStage.h"
#include "parameters/ParameterSpecs.h"

float GainStage::toGain (float gainDb)
{
    return juce::Decibels::decibelsToGain (gainDb, ParameterSpecs::gain.min);
}

void GainStage::prepare (double sampleRate, float gainDb)
{
    gain.prepare (sampleRate, toGain (gainDb));
}

void GainStage::update (float gainDb)
{
    gain.setTarget (toGain (gainDb));
}

void GainStage::process (juce::AudioBuffer<float>& buffer)
{
    gain.applyTo (buffer);
}
