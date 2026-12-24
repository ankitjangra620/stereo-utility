#pragma once

#include "parameters/ParameterSpecs.h"
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_gui_extra/juce_gui_extra.h>

// Connects every parameter in the table to the web page.
//
// For each parameter it makes a "relay", which the page finds by the parameter's ID
// (for example getSliderState("gain")), and an "attachment", which keeps the relay and
// the parameter in step in both directions. Which kind of relay a parameter gets depends
// on its kind in ParameterSpecs.h: numbers, switches and choice lists each have their own.
//
// Use it in this order, because the web view needs the relays before it exists:
//   1. construct the bridge
//   2. pass addTo() the web view's options
//   3. construct the web view
//   4. call attach()
class UiBridge
{
public:
    explicit UiBridge (juce::AudioProcessorValueTreeState& state);

    juce::WebBrowserComponent::Options addTo (juce::WebBrowserComponent::Options options);

    void attach();

private:
    // The relays and attachments for one kind of parameter.
    template <typename Relay, typename Attachment>
    class Group
    {
    public:
        void add (const char* id)
        {
            entries.push_back ({ id, std::make_unique<Relay> (id), nullptr });
        }

        juce::WebBrowserComponent::Options addTo (juce::WebBrowserComponent::Options options)
        {
            for (auto& entry : entries)
                options = options.withOptionsFrom (*entry.relay);

            return options;
        }

        void attach (juce::AudioProcessorValueTreeState& parameterTree)
        {
            for (auto& entry : entries)
                entry.attachment = std::make_unique<Attachment> (*parameterTree.getParameter (entry.id), *entry.relay, nullptr);
        }

    private:
        struct Entry
        {
            const char* id;
            std::unique_ptr<Relay> relay;
            // Declared after the relay, so it is destroyed first.
            std::unique_ptr<Attachment> attachment;
        };

        std::vector<Entry> entries;
    };

    juce::AudioProcessorValueTreeState& state;

    Group<juce::WebSliderRelay, juce::WebSliderParameterAttachment> sliders;
    Group<juce::WebToggleButtonRelay, juce::WebToggleButtonParameterAttachment> toggles;
    Group<juce::WebComboBoxRelay, juce::WebComboBoxParameterAttachment> choices;
};
