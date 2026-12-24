#include <PluginProcessor.h>
#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

namespace
{
    void processConstant (PluginProcessor& plugin, float left, float right)
    {
        juce::AudioBuffer<float> buffer (2, 64);
        juce::FloatVectorOperations::fill (buffer.getWritePointer (0), left, 64);
        juce::FloatVectorOperations::fill (buffer.getWritePointer (1), right, 64);

        juce::MidiBuffer midi;
        plugin.processBlock (buffer, midi);
    }
}

TEST_CASE ("Output peaks for the meter", "[levels]")
{
    PluginProcessor plugin;
    plugin.prepareToPlay (48000.0, 64);

    SECTION ("start at silence")
    {
        CHECK (plugin.takeOutputPeak (0) == 0.0f);
        CHECK (plugin.takeOutputPeak (1) == 0.0f);
    }

    SECTION ("report each channel, ignoring sign")
    {
        processConstant (plugin, -0.5f, 0.25f);

        CHECK (plugin.takeOutputPeak (0) == Catch::Approx (0.5f));
        CHECK (plugin.takeOutputPeak (1) == Catch::Approx (0.25f));
    }

    SECTION ("keep the loudest block until read, then start again")
    {
        processConstant (plugin, 0.8f, 0.8f);
        processConstant (plugin, 0.1f, 0.1f);

        CHECK (plugin.takeOutputPeak (0) == Catch::Approx (0.8f));
        CHECK (plugin.takeOutputPeak (0) == 0.0f);
    }
}
