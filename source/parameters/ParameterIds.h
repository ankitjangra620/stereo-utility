#pragma once

// The ID of every parameter. This is the only place they are written in C++.
// The web UI uses the same strings (see ui/src/parameters.ts).
//
// IDs are saved inside DAW projects, so never rename one after a release.
namespace ParameterIds
{
    inline constexpr auto gain = "gain";
    inline constexpr auto balance = "balance";
    inline constexpr auto width = "width";
    inline constexpr auto mute = "mute";
    inline constexpr auto polarity = "polarity";
}
