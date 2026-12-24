#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <dsp/GainStage.h>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

TEST_CASE ("GainStage", "[gain][dsp]")
{
    GainStage stage;

    SECTION ("0 dB leaves the audio unchanged")
    {
        stage.prepare (TestHelpers::sampleRate, 0.0f);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.25f);
        stage.process (block);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == Approx (0.25f));
    }

    SECTION ("-6 dB lowers both channels by the same amount")
    {
        stage.prepare (TestHelpers::sampleRate, -6.0f);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.25f);
        stage.process (block);

        const auto gain = juce::Decibels::decibelsToGain (-6.0f);
        CHECK (block.getSample (0, 100) == Approx (0.5f * gain));
        CHECK (block.getSample (1, 100) == Approx (0.25f * gain));
    }

    SECTION ("+6 dB raises the level")
    {
        stage.prepare (TestHelpers::sampleRate, 6.0f);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (block);

        CHECK (block.getSample (0, 0) == Approx (0.5f * juce::Decibels::decibelsToGain (6.0f)));
    }

    SECTION ("the bottom of the range is silence")
    {
        stage.prepare (TestHelpers::sampleRate, ParameterSpecs::gain.min);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (block);

        CHECK (block.getMagnitude (0, block.getNumSamples()) == 0.0f);
    }

    SECTION ("a change while playing glides instead of jumping")
    {
        stage.prepare (TestHelpers::sampleRate, 0.0f);
        stage.update (-24.0f);

        const auto target = 0.5f * juce::Decibels::decibelsToGain (-24.0f);

        // The glide lasts 20 ms (960 samples at 48 kHz), so it spans the first block and ends in the second.
        auto first = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (first);
        CHECK (first.getSample (0, 0) > 0.4f);
        CHECK (first.getSample (0, 511) > target * 2.0f);

        auto second = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (second);
        CHECK (second.getSample (0, 511) == Approx (target));
    }
}
