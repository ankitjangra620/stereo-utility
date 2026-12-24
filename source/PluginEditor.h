#pragma once

#include "PluginProcessor.h"
#include "editor/UiBridge.h"
#include <juce_gui_extra/juce_gui_extra.h>

//==============================================================================
// The editor is a single web view. The UI itself lives in /ui (React + Vite).
//
// Two ways to get the page:
//   - Release (and Debug by default): the built UI embedded in the plugin as BinaryData.
//   - Debug only: if the PAMPLEJUCE_UI_URL environment variable is set (for example
//     http://localhost:5173), the editor loads the Vite dev server instead, so UI edits
//     show up live without rebuilding the C++.
class PluginEditor : public juce::AudioProcessorEditor,
                     private juce::Timer
{
public:
    explicit PluginEditor (PluginProcessor&);
    ~PluginEditor() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    // Keeps the web view on our own page, so a link in the UI cannot navigate it away.
    class SinglePageBrowser final : public juce::WebBrowserComponent
    {
    public:
        SinglePageBrowser (const Options& options, juce::String devServerUrlIn)
            : WebBrowserComponent (options), devServerUrl (std::move (devServerUrlIn))
        {
        }

        bool pageAboutToLoad (const juce::String& newURL) override;

    private:
        juce::String devServerUrl;
    };

    // Sends the output levels to the page's meter.
    void timerCallback() override;

    PluginProcessor& processorRef;

    // Declaration order matters. The bridge makes the relays that the web view needs, so it
    // comes first. It is destroyed last, after the web view has stopped using them.
    UiBridge bridge;
    const juce::String devServerUrl;
    SinglePageBrowser webView;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PluginEditor)
};
