#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <dsp/MuteStage.h>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

TEST_CASE ("MuteStage", "[mute][dsp]")
{
    MuteStage stage;

    SECTION ("off leaves the audio unchanged")
    {
        stage.prepare (TestHelpers::sampleRate, false);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.25f);
        stage.process (block);

        CHECK (block.getSample (0, 0) == Approx (0.5f));
        CHECK (block.getSample (1, 0) == Approx (0.25f));
    }

    SECTION ("on gives silence on both channels")
    {
        stage.prepare (TestHelpers::sampleRate, true);
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.25f);
        stage.process (block);

        CHECK (block.getMagnitude (0, 0, block.getNumSamples()) == 0.0f);
        CHECK (block.getMagnitude (1, 0, block.getNumSamples()) == 0.0f);
    }

    SECTION ("muting while playing fades out quickly, then stays silent")
    {
        stage.prepare (TestHelpers::sampleRate, false);
        stage.update (true);

        // The fade lasts 5 ms (240 samples at 48 kHz).
        auto block = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (block);

        CHECK (block.getSample (0, 0) > 0.4f);
        CHECK (block.getSample (0, 100) < block.getSample (0, 0));
        CHECK (block.getSample (0, 511) == 0.0f);
    }

    SECTION ("unmuting brings the sound back")
    {
        stage.prepare (TestHelpers::sampleRate, true);
        stage.update (false);

        auto block = TestHelpers::makeStereoBlock (0.5f, 0.5f);
        stage.process (block);

        CHECK (block.getSample (0, 0) < 0.1f);
        CHECK (block.getSample (0, 511) == Approx (0.5f));
    }
}
