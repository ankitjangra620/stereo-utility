#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <dsp/BalanceStage.h>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

TEST_CASE ("BalanceStage", "[balance][dsp]")
{
    BalanceStage stage;

    // Runs a block of left = 0.5, right = 0.5 through a stage that is already at `percent`.
    const auto run = [&stage] (float percent)
    {
        stage.prepare (TestHelpers::sampleRate, percent);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (block);
        return block;
    };

    SECTION ("the centre leaves both channels as they are")
    {
        const auto block = run (0.0f);

        CHECK (block.getSample (0, 0) == 0.5f);
        CHECK (block.getSample (1, 0) == 0.5f);
    }

    SECTION ("fully left silences the right channel and keeps the left")
    {
        const auto block = run (-100.0f);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == 0.0f);
    }

    SECTION ("fully right silences the left channel and keeps the right")
    {
        const auto block = run (100.0f);

        CHECK (block.getSample (0, 0) == 0.0f);
        CHECK (block.getSample (1, 0) == Approx (0.5f));
    }

    SECTION ("halfway towards the left halves only the right channel")
    {
        const auto block = run (-50.0f);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == Approx (0.25f));
    }

    SECTION ("a change while playing glides instead of jumping")
    {
        stage.prepare (TestHelpers::sampleRate, 0.0f);
        stage.update (100.0f);

        // The glide lasts 20 ms (960 samples at 48 kHz). The left channel falls from 0.5 towards 0.
        auto first = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (first);
        CHECK (first.getSample (0, 0) > 0.4f);
        CHECK (first.getSample (0, 511) < first.getSample (0, 0));

        auto second = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (second);
        CHECK (second.getSample (0, 511) == 0.0f);
    }

    SECTION ("a mono block passes through unchanged")
    {
        stage.prepare (TestHelpers::sampleRate, -100.0f);
        auto block = TestHelpers::makeMonoBlock (0.5f);
        stage.process (block);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
    }
}
