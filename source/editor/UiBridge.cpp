#include "UiBridge.h"

UiBridge::UiBridge (juce::AudioProcessorValueTreeState& stateIn)
    : state (stateIn)
{
    for (const auto& spec : ParameterSpecs::floatSpecs)
        sliders.add (spec.id);

    for (const auto& spec : ParameterSpecs::toggleSpecs)
        toggles.add (spec.id);

    for (const auto& spec : ParameterSpecs::choiceSpecs)
        choices.add (spec.id);
}

juce::WebBrowserComponent::Options UiBridge::addTo (juce::WebBrowserComponent::Options options)
{
    options = sliders.addTo (options);
    options = toggles.addTo (options);
    return choices.addTo (options);
}

void UiBridge::attach()
{
    sliders.attach (state);
    toggles.attach (state);
    choices.attach (state);
}
