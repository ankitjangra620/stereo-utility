#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <dsp/WidthStage.h>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

TEST_CASE ("WidthStage", "[width][dsp]")
{
    WidthStage stage;

    // Runs a block of left = 0.8, right = 0.2 through a stage that is already at `percent`.
    // The two channels differ, so there is a "side" to widen or remove.
    const auto run = [&stage] (float percent)
    {
        stage.prepare (TestHelpers::sampleRate, percent);
        auto block = TestHelpers::makeStereoBlock (0.8f, 0.2f);
        stage.process (block);
        return block;
    };

    SECTION ("100 % leaves the audio exactly as it is")
    {
        const auto block = run (100.0f);

        CHECK (juce::exactlyEqual (block.getSample (0, 0), 0.8f));
        CHECK (juce::exactlyEqual (block.getSample (1, 0), 0.2f));
    }

    SECTION ("0 % makes both channels the same (mono)")
    {
        const auto block = run (0.0f);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == Approx (0.5f));
    }

    SECTION ("200 % pushes the channels further apart")
    {
        const auto block = run (200.0f);

        // mid = 0.5, side = 0.3, doubled to 0.6
        CHECK (block.getSample (0, 0) == Approx (1.1f));
        CHECK (block.getSample (1, 0) == Approx (-0.1f));
    }

    SECTION ("a sound that is the same in both channels does not change at any width")
    {
        stage.prepare (TestHelpers::sampleRate, 200.0f);
        auto wide = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (wide);
        CHECK (wide.getSample (0, 0) == Approx (0.5f));
        CHECK (wide.getSample (1, 0) == Approx (0.5f));

        stage.prepare (TestHelpers::sampleRate, 0.0f);
        auto narrow = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (narrow);
        CHECK (narrow.getSample (0, 0) == Approx (0.5f));
        CHECK (narrow.getSample (1, 0) == Approx (0.5f));
    }

    SECTION ("a change while playing glides instead of jumping")
    {
        stage.prepare (TestHelpers::sampleRate, 100.0f);
        stage.update (0.0f);

        // The glide lasts 20 ms (960 samples at 48 kHz). The left channel falls from 0.8 towards 0.5.
        auto first = TestHelpers::makeStereoBlock (0.8f, 0.2f);
        stage.process (first);
        CHECK (first.getSample (0, 0) > 0.75f);
        CHECK (first.getSample (0, 511) < first.getSample (0, 0));

        auto second = TestHelpers::makeStereoBlock (0.8f, 0.2f);
        stage.process (second);
        CHECK (second.getSample (0, 511) == Approx (0.5f));
    }

    SECTION ("a mono block passes through unchanged")
    {
        stage.prepare (TestHelpers::sampleRate, 0.0f);
        auto block = TestHelpers::makeMonoBlock (0.8f);
        stage.process (block);

        CHECK (block.getSample (0, 0) == Approx (0.8f));
    }
}
