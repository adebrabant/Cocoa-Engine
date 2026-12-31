#pragma once

#include "Core/Color.hpp"
#include "Graphics/SortLayer.hpp"
#include "Graphics/GraphicsHandles.hpp"
#include <string>

namespace Cocoa::Scenes
{
    struct TextComponent
    {
        Graphics::FontHandle Font{};
        Graphics::MaterialHandle Material{};
        std::string Text{};
        Core::Color Color{};
        Graphics::SortLayer SortingLayer{Graphics::SortLayer::World};
        int SortingOrder{0};
    };
}
