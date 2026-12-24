#include "ParameterReader.h"

namespace
{
    std::atomic<float>* findValue (juce::AudioProcessorValueTreeState& state, const char* id)
    {
        auto* value = state.getRawParameterValue (id);
        jassert (value != nullptr); // an ID that is not in the parameter table
        return value;
    }
}

ParameterReader::ParameterReader (juce::AudioProcessorValueTreeState& state)
    : gain (findValue (state, ParameterIds::gain)),
      balance (findValue (state, ParameterIds::balance)),
      width (findValue (state, ParameterIds::width)),
      mute (findValue (state, ParameterIds::mute)),
      polarity (findValue (state, ParameterIds::polarity))
{
}

StereoSettings ParameterReader::read() const noexcept
{
    StereoSettings settings;

    settings.gainDb = gain->load();
    settings.balancePercent = balance->load();
    settings.widthPercent = width->load();
    settings.muted = mute->load() >= 0.5f;
    // A choice parameter's raw value is the number of the option.
    settings.polarity = static_cast<Polarity> (juce::roundToInt (polarity->load()));

    return settings;
}
