#pragma once

#include "Graphics/GraphicsHandles.hpp"

#include <string>

namespace Cocoa::Graphics
{
	class TextureManager;
	class ShaderManager;
	class MaterialManager;
	class SpriteManager;
	class FontAtlasManager;
}

namespace Cocoa::Assets
{
	class AssetDatabase;
	class AssetSource;
	class AssetManager;

	class ResourceLoader
	{
	public:
		ResourceLoader(
			AssetDatabase& assetDatabase,
			AssetSource& assetSource,
			AssetManager& assetManager,
			Graphics::TextureManager& textureManager,
			Graphics::ShaderManager& shaderManager,
			Graphics::MaterialManager& materialManager,
			Graphics::SpriteManager& spriteManager,
			Graphics::FontAtlasManager& fontAtlasManager
		);

		~ResourceLoader() = default;

		ResourceLoader(const ResourceLoader&) = delete;
		ResourceLoader& operator=(const ResourceLoader&) = delete;

		ResourceLoader(ResourceLoader&&) = delete;
		ResourceLoader& operator=(ResourceLoader&&) = delete;

		[[nodiscard]] Graphics::TextureHandle LoadTexture(const std::string& textureId) const;
		[[nodiscard]] Graphics::ShaderHandle LoadShader(const std::string& shaderId) const;
		[[nodiscard]] Graphics::MaterialHandle LoadMaterial(const std::string& materialId) const;
		[[nodiscard]] Graphics::SpriteHandle LoadSprite(const std::string& spriteId) const;
		[[nodiscard]] Graphics::FontHandle LoadFont(const std::string& fontId) const;

	private:
		AssetDatabase& m_assetDatabase;
		AssetSource& m_assetSource;
		AssetManager& m_assetManager;
		Graphics::TextureManager& m_textureManager;
		Graphics::ShaderManager& m_shaderManager;
		Graphics::MaterialManager& m_materialManager;
		Graphics::SpriteManager& m_spriteManager;
		Graphics::FontAtlasManager& m_fontAtlasManager;
	};
}