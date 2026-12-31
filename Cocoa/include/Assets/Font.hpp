#pragma once

#include <vector>
#include <cstdint>
#include <unordered_map>

namespace Cocoa::Assets
{
    struct Glyph
    {
        uint32_t Width{};
        uint32_t Height{};
        std::vector<uint8_t> Data{};
        int HorizontalBearing{};
        int VerticalBearing{};
        float HorizontalCursorAdvancement{};
    };

    struct Font
    {
        std::unordered_map<unsigned char, Glyph> Glyphs{};
    };
}