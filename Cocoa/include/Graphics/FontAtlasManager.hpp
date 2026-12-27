#pragma once

#include "Graphics/FontAtlas.hpp"
#include "Graphics/GraphicsHandles.hpp"
#include <unordered_map>
#include <string>

namespace Cocoa::Graphics
{
    class FontAtlasManager
    {
    public:
        FontAtlasManager();

        FontAtlasManager(const FontAtlasManager&) = delete;
        FontAtlasManager& operator=(const FontAtlasManager&) = delete;

        FontHandle Load(const std::string& id, std::unordered_map<unsigned char, Character>& characters);
        const FontAtlas& Get(const FontHandle& handle) const;
        bool TryGetHandle(const std::string& id, FontHandle& outHandle) const;

    private:
        std::unordered_map<uint32_t, FontAtlas> m_fonts;
        std::unordered_map<std::string, FontHandle> m_handles;
        uint32_t m_nextId;
    };
}
