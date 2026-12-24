#include "ParameterLayout.h"
#include "ParameterSpecs.h"

namespace
{
    // Version 1 of every parameter. Raise it only if a released parameter changes its meaning.
    juce::ParameterID makeId (const char* id)
    {
        return juce::ParameterID { id, 1 };
    }

    std::unique_ptr<juce::RangedAudioParameter> makeParameter (const ParameterSpecs::FloatSpec& spec)
    {
        return std::make_unique<juce::AudioParameterFloat> (makeId (spec.id),
                                                            spec.name,
                                                            juce::NormalisableRange<float> { spec.min, spec.max, spec.step },
                                                            spec.defaultValue,
                                                            juce::AudioParameterFloatAttributes {}.withLabel (spec.unit));
    }

    std::unique_ptr<juce::RangedAudioParameter> makeParameter (const ParameterSpecs::ToggleSpec& spec)
    {
        return std::make_unique<juce::AudioParameterBool> (makeId (spec.id), spec.name, spec.defaultValue);
    }

    std::unique_ptr<juce::RangedAudioParameter> makeParameter (const ParameterSpecs::ChoiceSpec& spec)
    {
        juce::StringArray options;

        for (const auto* option : spec.options)
            options.add (option);

        return std::make_unique<juce::AudioParameterChoice> (makeId (spec.id), spec.name, options, spec.defaultIndex);
    }
}

juce::AudioProcessorValueTreeState::ParameterLayout createParameterLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;

    for (const auto& spec : ParameterSpecs::floatSpecs)
        layout.add (makeParameter (spec));

    for (const auto& spec : ParameterSpecs::toggleSpecs)
        layout.add (makeParameter (spec));

    for (const auto& spec : ParameterSpecs::choiceSpecs)
        layout.add (makeParameter (spec));

    return layout;
}
