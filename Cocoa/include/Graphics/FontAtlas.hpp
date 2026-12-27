#pragma once

#include "Graphics/GraphicsHandles.hpp"
#include <string>
#include <unordered_map>

namespace Cocoa::Graphics
{
    struct Character
    {
        TextureHandle Texture{};
        uint32_t Width{};
        uint32_t Height{};
        int HorizontalBearing{};
        int VerticalBearing{};
        float HorizontalCursorAdvancement{};
    };

    struct FontAtlas
    {
        std::string Id;
        std::unordered_map<unsigned char, Character> Characters;
    };
}