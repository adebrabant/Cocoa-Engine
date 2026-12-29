#pragma once

#include "Core/Color.hpp"
#include "Graphics/GraphicsHandles.hpp"
#include <string>

namespace Cocoa::Scenes
{
    struct TextComponent
    {
        Graphics::FontHandle Font{};
        std::string Text{};
        Core::Color Color{};

        // TODO: When an editor is introduced return back to this
        //std::string FontFamily{}; // Roboto, Arial
        //std::string FontWeight{}; // regular, bold, black
        //std::string FontStyle{}; // normal, italic
        //uint32_t FontSize{0};
    };
}
