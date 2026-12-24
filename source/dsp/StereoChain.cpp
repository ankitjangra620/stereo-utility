#include "StereoChain.h"

void StereoChain::prepare (double sampleRate, const StereoSettings& settings)
{
    polarity.prepare (sampleRate, settings.polarity);
    width.prepare (sampleRate, settings.widthPercent);
    balance.prepare (sampleRate, settings.balancePercent);
    gain.prepare (sampleRate, settings.gainDb);
    mute.prepare (sampleRate, settings.muted);
}

void StereoChain::update (const StereoSettings& settings)
{
    polarity.update (settings.polarity);
    width.update (settings.widthPercent);
    balance.update (settings.balancePercent);
    gain.update (settings.gainDb);
    mute.update (settings.muted);
}

void StereoChain::process (juce::AudioBuffer<float>& buffer)
{
    // The order matters. For example, width has to come before balance:
    // balance changes the left and right levels, and width compares them.
    polarity.process (buffer);
    width.process (buffer);
    balance.process (buffer);
    gain.process (buffer);
    mute.process (buffer);
}
