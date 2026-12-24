#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

// Every check loops over the table in ParameterSpecs.h, so a new parameter is tested
// as soon as it has a row there.
TEST_CASE ("Parameters match the table", "[parameters]")
{
    PluginProcessor plugin;

    SECTION ("there is exactly one parameter for each row of the table")
    {
        const auto rows = ParameterSpecs::floatSpecs.size() + ParameterSpecs::toggleSpecs.size() + ParameterSpecs::choiceSpecs.size();

        CHECK (static_cast<size_t> (plugin.getParameters().size()) == rows);
    }

    SECTION ("numbers have the table's range and default")
    {
        for (const auto& spec : ParameterSpecs::floatSpecs)
        {
            INFO (spec.id);
            auto* parameter = plugin.apvts.getParameter (spec.id);
            REQUIRE (parameter != nullptr);

            CHECK (parameter->convertFrom0to1 (0.0f) == Approx (spec.min).margin (0.01));
            CHECK (parameter->convertFrom0to1 (1.0f) == Approx (spec.max).margin (0.01));
            CHECK (TestHelpers::getParameter (plugin, spec.id) == Approx (spec.defaultValue).margin (0.01));
        }
    }

    SECTION ("switches have the table's default")
    {
        for (const auto& spec : ParameterSpecs::toggleSpecs)
        {
            INFO (spec.id);
            REQUIRE (plugin.apvts.getParameter (spec.id) != nullptr);

            CHECK (TestHelpers::getParameter (plugin, spec.id) == Approx (spec.defaultValue ? 1.0f : 0.0f).margin (0.01));
        }
    }

    SECTION ("choice lists have the table's options and default")
    {
        for (const auto& spec : ParameterSpecs::choiceSpecs)
        {
            INFO (spec.id);
            auto* parameter = dynamic_cast<juce::AudioParameterChoice*> (plugin.apvts.getParameter (spec.id));
            REQUIRE (parameter != nullptr);

            REQUIRE (static_cast<size_t> (parameter->choices.size()) == spec.options.size());

            for (size_t i = 0; i < spec.options.size(); ++i)
                CHECK (parameter->choices[static_cast<int> (i)] == juce::String (spec.options[i]));

            CHECK (TestHelpers::getParameter (plugin, spec.id) == Approx (static_cast<float> (spec.defaultIndex)).margin (0.01));
        }
    }

    SECTION ("the settings read from the parameters start at the defaults")
    {
        ParameterReader reader (plugin.apvts);
        const StereoSettings defaults;
        const auto settings = reader.read();

        CHECK (settings.gainDb == Approx (defaults.gainDb).margin (0.01));
        CHECK (settings.balancePercent == Approx (defaults.balancePercent).margin (0.01));
        CHECK (settings.widthPercent == Approx (defaults.widthPercent).margin (0.01));
        CHECK (settings.muted == defaults.muted);
        CHECK (settings.polarity == defaults.polarity);
    }
}
