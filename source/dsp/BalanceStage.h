#pragma once

#include "SmoothedParameter.h"

// Moves the balance between the left and the right channel.
// Turning towards one side makes the other side quieter. The side you turn towards is left alone.
// A mono signal has no left and right, so it passes through unchanged.
class BalanceStage
{
public:
    void prepare (double sampleRate, float balancePercent);
    void update (float balancePercent);
    void process (juce::AudioBuffer<float>& buffer);

private:
    // -100 % (all left) to +100 % (all right) becomes -1 to +1.
    static float toPosition (float balancePercent) { return balancePercent / 100.0f; }

    SmoothedParameter position;
};
