#pragma once

#include "dsp/PeakMeter.h"
#include "dsp/StereoChain.h"
#include "parameters/ParameterReader.h"
#include <juce_audio_processors/juce_audio_processors.h>

#if (MSVC)
#include "ipps.h"
#endif

// The plugin. It only connects the parts: the parameters, the chain of stages that
// changes the sound, and the meter. The work itself lives in parameters/ and dsp/.
class PluginProcessor : public juce::AudioProcessor
{
public:
    PluginProcessor();
    ~PluginProcessor() override;

    void prepareToPlay (double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

    bool isBusesLayoutSupported (const BusesLayout& layouts) const override;

    void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram (int index) override;
    const juce::String getProgramName (int index) override;
    void changeProgramName (int index, const juce::String& newName) override;

    void getStateInformation (juce::MemoryBlock& destData) override;
    void setStateInformation (const void* data, int sizeInBytes) override;

    // Loudest output sample (0 = silence, 1 = full scale) on channel 0 or 1 since the last call.
    // The editor polls this to draw the meter. Lock-free; meant for a single reader.
    float takeOutputPeak (int channel) noexcept;

    // Owns all parameters and the saved state. The web UI attaches to these.
    juce::AudioProcessorValueTreeState apvts;

private:
    // Declared after apvts: it reads parameters that apvts creates.
    ParameterReader parameters;
    StereoChain chain;
    PeakMeter meter;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginProcessor)
};
