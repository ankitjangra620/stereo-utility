#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>
#include <helpers/AudioTestHelpers.h>

using Catch::Approx;

TEST_CASE ("Every setting is saved and restored", "[state]")
{
    // Something other than the default for each parameter.
    PluginProcessor original;
    TestHelpers::setParameter (original, ParameterIds::gain, -12.0f);
    TestHelpers::setParameter (original, ParameterIds::balance, 40.0f);
    TestHelpers::setParameter (original, ParameterIds::width, 150.0f);
    TestHelpers::setParameter (original, ParameterIds::mute, 1.0f);
    TestHelpers::setParameter (original, ParameterIds::polarity, 3.0f);

    juce::MemoryBlock saved;
    original.getStateInformation (saved);
    REQUIRE (saved.getSize() > 0);

    // A new plugin, like the host makes when a project is opened.
    PluginProcessor restored;
    restored.setStateInformation (saved.getData(), static_cast<int> (saved.getSize()));

    CHECK (TestHelpers::getParameter (restored, ParameterIds::gain) == Approx (-12.0f));
    CHECK (TestHelpers::getParameter (restored, ParameterIds::balance) == Approx (40.0f));
    CHECK (TestHelpers::getParameter (restored, ParameterIds::width) == Approx (150.0f));
    CHECK (TestHelpers::getParameter (restored, ParameterIds::mute) == Approx (1.0f));
    CHECK (TestHelpers::getParameter (restored, ParameterIds::polarity) == Approx (3.0f));
}

TEST_CASE ("The restored settings reach the sound", "[state]")
{
    PluginProcessor original;
    TestHelpers::setParameter (original, ParameterIds::polarity, 1.0f); // the left channel is flipped

    juce::MemoryBlock saved;
    original.getStateInformation (saved);

    PluginProcessor restored;
    restored.setStateInformation (saved.getData(), static_cast<int> (saved.getSize()));

    const auto block = TestHelpers::processWithPlugin (restored, 0.5f, 0.25f);

    CHECK (block.getSample (0, 0) == Approx (-0.5f));
    CHECK (block.getSample (1, 0) == Approx (0.25f));
}
