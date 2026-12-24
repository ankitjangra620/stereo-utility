#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <dsp/PolarityStage.h>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

TEST_CASE ("PolarityStage", "[polarity][dsp]")
{
    PolarityStage stage;

    // Runs a block of left = 0.5, right = 0.25 through a stage that is already at `polarity`.
    const auto run = [&stage] (Polarity polarity)
    {
        stage.prepare (TestHelpers::sampleRate, polarity);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.25f);
        stage.process (block);
        return block;
    };

    SECTION ("normal changes nothing")
    {
        const auto block = run (Polarity::normal);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == Approx (0.25f));
    }

    SECTION ("left flips only the left channel")
    {
        const auto block = run (Polarity::left);

        CHECK (block.getSample (0, 0) == Approx (-0.5f));
        CHECK (block.getSample (1, 0) == Approx (0.25f));
    }

    SECTION ("right flips only the right channel")
    {
        const auto block = run (Polarity::right);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == Approx (-0.25f));
    }

    SECTION ("both flips both channels")
    {
        const auto block = run (Polarity::both);

        CHECK (block.getSample (0, 0) == Approx (-0.5f));
        CHECK (block.getSample (1, 0) == Approx (-0.25f));
    }

    SECTION ("a change while playing glides through zero instead of jumping")
    {
        stage.prepare (TestHelpers::sampleRate, Polarity::normal);
        stage.update (Polarity::left);

        // The glide lasts 20 ms (960 samples at 48 kHz): from +1 down through 0 (halfway) to -1.
        auto first = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (first);
        CHECK (first.getSample (0, 0) > 0.4f);
        CHECK (std::abs (first.getSample (0, 479)) < 0.01f);
        CHECK (first.getSample (1, 100) == Approx (0.5f)); // the right channel is untouched

        auto second = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (second);
        CHECK (second.getSample (0, 511) == Approx (-0.5f));
    }

    SECTION ("a mono block is handled: only the left setting applies")
    {
        stage.prepare (TestHelpers::sampleRate, Polarity::left);
        auto flipped = TestHelpers::makeMonoBlock (0.5f);
        stage.process (flipped);
        CHECK (flipped.getSample (0, 0) == Approx (-0.5f));

        stage.prepare (TestHelpers::sampleRate, Polarity::right);
        auto unchanged = TestHelpers::makeMonoBlock (0.5f);
        stage.process (unchanged);
        CHECK (unchanged.getSample (0, 0) == Approx (0.5f));
    }
}
