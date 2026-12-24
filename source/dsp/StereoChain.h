#pragma once

#include "BalanceStage.h"
#include "GainStage.h"
#include "MuteStage.h"
#include "PolarityStage.h"
#include "StereoSettings.h"
#include "WidthStage.h"

// All the stages, run one after the other. The order of the sound is written here and nowhere else.
class StereoChain
{
public:
    // Call before playback starts. The stages begin at these settings, with no fade-in.
    void prepare (double sampleRate, const StereoSettings& settings);

    // Call for every block, before process(). The stages glide to the new settings.
    void update (const StereoSettings& settings);

    void process (juce::AudioBuffer<float>& buffer);

private:
    PolarityStage polarity;
    WidthStage width;
    BalanceStage balance;
    GainStage gain;
    MuteStage mute;
};
