#include "PluginEditor.h"
#include "Haptics.h"
#include "editor/UiResources.h"

namespace
{
    // Only Debug builds may load a page from a dev server. A shipped plugin never does.
    // This must be #if, not a plain if: JUCE defines JUCE_DEBUG only in Debug builds, so in a
    // Release build the name does not exist and the code would not compile.
    juce::String getDevServerUrl()
    {
       #if JUCE_DEBUG
        return juce::SystemStats::getEnvironmentVariable ("PAMPLEJUCE_UI_URL", {});
       #else
        return {};
       #endif
    }

    // Called by the page as haptic("generic" | "alignment" | "levelChange").
    void performHaptic (const juce::Array<juce::var>& arguments, juce::WebBrowserComponent::NativeFunctionCompletion complete)
    {
        const auto name = arguments.isEmpty() ? juce::String() : arguments[0].toString();

        Haptics::perform (name == "alignment"     ? Haptics::Pattern::alignment
                          : name == "levelChange" ? Haptics::Pattern::levelChange
                                                  : Haptics::Pattern::generic);
        complete ({});
    }

    juce::WebBrowserComponent::Options makeBrowserOptions (UiBridge& bridge, const juce::String& devServerUrl)
    {
        auto options = juce::WebBrowserComponent::Options {};

       #if JUCE_WINDOWS
        // The default Windows backend is Internet Explorer, which cannot run a modern UI.
        options = options.withBackend (juce::WebBrowserComponent::Options::Backend::webview2)
                         .withWinWebView2Options (juce::WebBrowserComponent::Options::WinWebView2 {}
                                                      .withUserDataFolder (juce::File::getSpecialLocation (juce::File::tempDirectory)));
       #endif

        // Allowing the dev server to reach our resources is a development convenience only.
        std::optional<juce::String> allowedOrigin;

        if (devServerUrl.isNotEmpty())
            allowedOrigin = juce::URL (devServerUrl).getOrigin();

        return bridge.addTo (options.withNativeIntegrationEnabled())
                     .withNativeFunction ("haptic", performHaptic)
                     .withResourceProvider ([] (const auto& url) { return getUiResource (url); }, allowedOrigin);
    }
}

//==============================================================================
bool PluginEditor::SinglePageBrowser::pageAboutToLoad (const juce::String& newURL)
{
    if (newURL.startsWith (getResourceProviderRoot()))
        return true;

    return devServerUrl.isNotEmpty() && newURL.startsWith (devServerUrl);
}

//==============================================================================
PluginEditor::PluginEditor (PluginProcessor& p)
    : AudioProcessorEditor (&p),
      processorRef (p),
      bridge (p.apvts),
      devServerUrl (getDevServerUrl()),
      webView (makeBrowserOptions (bridge, devServerUrl), devServerUrl)
{
    // The web view exists now, so the parameters can be attached to the page.
    bridge.attach();

    addAndMakeVisible (webView);

    webView.goToURL (devServerUrl.isNotEmpty() ? devServerUrl
                                               : juce::WebBrowserComponent::getResourceProviderRoot());

    setSize (640, 420);
    startTimerHz (30);
}

PluginEditor::~PluginEditor()
{
    stopTimer();
}

void PluginEditor::timerCallback()
{
    const juce::Array<juce::var> peaks { processorRef.takeOutputPeak (0), processorRef.takeOutputPeak (1) };
    webView.emitEventIfBrowserIsVisible ("levels", peaks);
}

void PluginEditor::paint (juce::Graphics& g)
{
    // Visible only for a moment while the web view loads. Matches the UI's background.
    g.fillAll (juce::Colour (0xff16181d));
}

void PluginEditor::resized()
{
    webView.setBounds (getLocalBounds());
}
