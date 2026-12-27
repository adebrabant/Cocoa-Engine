#include "Graphics/FontAtlasManager.hpp"

#include <stdexcept>

namespace Cocoa::Graphics
{
    FontAtlasManager::FontAtlasManager() :
        m_fonts(),
        m_handles(),
        m_nextId(1)
    {

    }

    FontHandle FontAtlasManager::Load(const std::string& id, std::unordered_map<unsigned char, Character>& characters)
    {
        if (const auto it = m_handles.find(id); it != m_handles.end())
        {
            return it->second;
        }

        FontHandle handle{ .Id = m_nextId++ };
        FontAtlas fontAtlas
        {
            .Id = id,
            .Characters = std::move(characters)
        };

        m_handles.emplace(id, handle);
        m_fonts.emplace(handle.Id, std::move(fontAtlas));

        return handle;
    }

    const FontAtlas& FontAtlasManager::Get(const FontHandle& handle) const
    {
        const auto it = m_fonts.find(handle.Id);
        if (it == m_fonts.end())
        {
            throw std::runtime_error(
                "No Font found with the font id: " +
                std::to_string(handle.Id)
            );
        }

        return it->second;
    }

    bool FontAtlasManager::TryGetHandle(const std::string& id, FontHandle& outHandle) const
    {
        if (const auto it = m_handles.find(id); it != m_handles.end())
        {
            outHandle = it->second;
            return true;
        }

        outHandle = FontHandle{ .Id = 0 };
        return false;
    }
}
