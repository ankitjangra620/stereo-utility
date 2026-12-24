#pragma once

#include <juce_audio_processors/juce_audio_processors.h>

// Builds every plugin parameter from the table in ParameterSpecs.h.
juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout();
