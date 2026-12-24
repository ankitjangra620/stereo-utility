#pragma once

#include "SmoothedParameter.h"

// Sets how far apart the left and the right channel feel.
//
// The sound is split into "mid" (what both channels share) and "side" (what differs between them).
// The side is scaled, then the two are put back together:
//   0 %   the side is removed, so left and right are the same (mono)
//   100 % unchanged
//   200 % the side is doubled, so the sound is wider
//
// A mono signal has no side, so it passes through unchanged.
class WidthStage
{
public:
    void prepare (double sampleRate, float widthPercent);
    void update (float widthPercent);
    void process (juce::AudioBuffer<float>& buffer);

private:
    static float toFactor (float widthPercent) { return widthPercent / 100.0f; }

    SmoothedParameter factor;
};
