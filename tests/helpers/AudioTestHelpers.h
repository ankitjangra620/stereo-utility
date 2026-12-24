#pragma once

#include <PluginProcessor.h>
#include <juce_audio_basics/juce_audio_basics.h>

// Helpers shared by every test file, so none of them repeats this code.
namespace TestHelpers
{
    inline constexpr double sampleRate = 48000.0;
    inline constexpr int blockSize = 512;

    // A stereo block where every sample on the left is `left` and every sample on the right is `right`.
    inline juce::AudioBuffer<float> makeStereoBlock (float left, float right, int numSamples = blockSize)
    {
        juce::AudioBuffer<float> buffer (2, numSamples);
        juce::FloatVectorOperations::fill (buffer.getWritePointer (0), left, numSamples);
        juce::FloatVectorOperations::fill (buffer.getWritePointer (1), right, numSamples);
        return buffer;
    }

    // A one-channel block where every sample is `value`.
    inline juce::AudioBuffer<float> makeMonoBlock (float value, int numSamples = 64)
    {
        juce::AudioBuffer<float> buffer (1, numSamples);
        juce::FloatVectorOperations::fill (buffer.getWritePointer (0), value, numSamples);
        return buffer;
    }

    // Sets a parameter the way a host would. `realValue` is in the parameter's own units
    // (for example -6 for -6 dB, 1 for an on/off switch that is on, 3 for the fourth choice).
    inline void setParameter (PluginProcessor& plugin, const char* id, float realValue)
    {
        auto* parameter = plugin.apvts.getParameter (id);
        parameter->setValueNotifyingHost (parameter->convertTo0to1 (realValue));
    }

    // The current value of a parameter, in the parameter's own units.
    inline float getParameter (PluginProcessor& plugin, const char* id)
    {
        return plugin.apvts.getRawParameterValue (id)->load();
    }

    // Runs one block through the whole plugin. prepareToPlay comes first, so the stages start
    // at the current settings and there is no fade to wait for.
    inline juce::AudioBuffer<float> processWithPlugin (PluginProcessor& plugin, float left, float right)
    {
        plugin.prepareToPlay (sampleRate, blockSize);

        auto buffer = makeStereoBlock (left, right);
        juce::MidiBuffer midi;
        plugin.processBlock (buffer, midi);

        return buffer;
    }
}
