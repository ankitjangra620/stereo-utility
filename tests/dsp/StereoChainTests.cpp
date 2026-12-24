#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <dsp/StereoChain.h>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

TEST_CASE ("StereoChain", "[chain][dsp]")
{
    StereoChain chain;
    StereoSettings settings;

    // Runs a block of left = 0.8, right = 0.2 through a chain that starts at `settings`.
    const auto run = [&chain, &settings]
    {
        chain.prepare (TestHelpers::sampleRate, settings);
        auto block = TestHelpers::makeStereoBlock (0.8f, 0.2f);
        chain.process (block);
        return block;
    };

    SECTION ("the default settings leave the audio unchanged")
    {
        const auto block = run();

        CHECK (block.getSample (0, 0) == Approx (0.8f));
        CHECK (block.getSample (1, 0) == Approx (0.2f));
    }

    SECTION ("mute silences everything, whatever the other settings are")
    {
        settings.muted = true;
        settings.gainDb = 12.0f;
        settings.widthPercent = 200.0f;
        const auto block = run();

        CHECK (block.getMagnitude (0, block.getNumSamples()) == 0.0f);
    }

    SECTION ("the stages work together")
    {
        settings.gainDb = -6.0f;
        settings.polarity = Polarity::both;
        const auto block = run();

        const auto gain = juce::Decibels::decibelsToGain (-6.0f);
        CHECK (block.getSample (0, 0) == Approx (-0.8f * gain));
        CHECK (block.getSample (1, 0) == Approx (-0.2f * gain));
    }

    SECTION ("width is applied before balance")
    {
        // Width first: mono gives 0.5 on both sides, then balance silences the right.
        // Balance first would give 0.8 and 0, and a mono mix of that would be 0.4 on both sides.
        settings.widthPercent = 0.0f;
        settings.balancePercent = -100.0f;
        const auto block = run();

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == 0.0f);
    }

    SECTION ("changing the settings while playing glides to the new values")
    {
        chain.prepare (TestHelpers::sampleRate, settings);
        settings.muted = true;
        chain.update (settings);

        auto first = TestHelpers::makeStereoBlock (0.8f, 0.2f);
        chain.process (first);
        CHECK (first.getSample (0, 0) > 0.7f);
        CHECK (first.getSample (0, 511) == 0.0f);
    }
}
