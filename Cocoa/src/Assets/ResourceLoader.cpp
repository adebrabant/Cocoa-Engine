#include "Assets/ResourceLoader.hpp"
#include "Assets/AssetDatabase.hpp"
#include "Assets/AssetSource.hpp"
#include "Assets/AssetManager.hpp"
#include "Graphics/ShaderManager.hpp"
#include "Graphics/TextureManager.hpp"
#include "Graphics/MaterialManager.hpp"
#include "Graphics/SpriteManager.hpp"
#include "Graphics/FontAtlasManager.hpp"
#include "Graphics/GraphicsHandles.hpp"
#include "Graphics/TextureSpec.hpp"
#include "Graphics/Texture2D.hpp"
#include "Assets/Image.hpp"

#include <cstdint>
#include <vector>
#include <unordered_map>

namespace Cocoa::Assets
{
	ResourceLoader::ResourceLoader(
		AssetDatabase& assetDatabase, 
		AssetSource& assetSource,
		AssetManager& assetManager, 
		Graphics::TextureManager& textureManager, 
		Graphics::ShaderManager& shaderManager, 
		Graphics::MaterialManager& materialManager,
		Graphics::SpriteManager& spriteManager,
		Graphics::FontAtlasManager& fontAtlasManager
	) :
		m_assetDatabase(assetDatabase),
		m_assetSource(assetSource),
		m_assetManager(assetManager),
		m_textureManager(textureManager),
		m_shaderManager(shaderManager),
		m_materialManager(materialManager),
		m_spriteManager(spriteManager),
		m_fontAtlasManager(fontAtlasManager)
	{

	}

	Graphics::TextureHandle ResourceLoader::LoadTexture(const std::string& textureId) const
	{
		const TextureRecord& record = m_assetDatabase.GetTextureInfo(textureId);

		if (Graphics::TextureHandle handle; m_textureManager.TryGetHandle(record.Id, handle))
			return handle;

		const Image& image = m_assetManager.LoadImage(
			record.Path,
			m_assetSource.ReadBytes(record.Path)
		);
		const Graphics::TextureSpec spec
		{
			.Id = record.Id,
			.Width = static_cast<uint32_t>(image.Width),
			.Height = static_cast<uint32_t>(image.Height),
			.Format = Graphics::TextureSpec::ParseFormat(record.Format, image.Channels),
			.MinFilter = Graphics::TextureSpec::ParseFilter(record.MinFilter),
			.MagFilter = Graphics::TextureSpec::ParseFilter(record.MagFilter),
			.WrapS = Graphics::TextureSpec::ParseWrap(record.WrapS),
			.WrapT = Graphics::TextureSpec::ParseWrap(record.WrapT),
			.GenerateMipmaps = record.GenerateMipmaps
		};

		return m_textureManager.Load(spec, image.Pixels.data());
	}

	Graphics::ShaderHandle ResourceLoader::LoadShader(const std::string& shaderId) const
	{
		const ShaderRecord& record = m_assetDatabase.GetShaderInfo(shaderId);

		if (Graphics::ShaderHandle handle; m_shaderManager.TryGetHandle(record.Id, handle))
			return handle;

		const ShaderSource& source = m_assetManager.LoadShader(
			record.Id,
			m_assetSource.ReadBytes(record.VertexPath),
			m_assetSource.ReadBytes(record.FragmentPath)
		);

		return m_shaderManager.Load(
			record.Id,
			source.Vertex,
			source.Fragment
		);
	}

	Graphics::MaterialHandle ResourceLoader::LoadMaterial(const std::string& materialId) const
	{
		const MaterialRecord& record = m_assetDatabase.GetMaterialInfo(materialId);
		const Graphics::ShaderHandle shaderHandle = LoadShader(record.ShaderId);
		
		return m_materialManager.Load(
			materialId,
			shaderHandle,
			record.BlendMode,
			record.Tint
		);
	}

	Graphics::SpriteHandle ResourceLoader::LoadSprite(const std::string& spriteId) const
	{
		const SpriteRecord& record = m_assetDatabase.GetSpriteInfo(spriteId);
		const Graphics::TextureHandle textureHandle = LoadTexture(record.TextureId);
		const Graphics::Texture2D& texture2D = m_textureManager.Get(textureHandle);
		const Math::Vector2f textureSize(
			static_cast<float>(texture2D.GetWidth()),
			static_cast<float>(texture2D.GetHeight())
		);

		return m_spriteManager.Load(
			record.Id,
			textureHandle,
			record.MinPixel,
			record.MaxPixel,
			textureSize
		);
	}

	Graphics::FontHandle ResourceLoader::LoadFont(const std::string& fontId) const
	{
		const FontRecord& record = m_assetDatabase.GetFontInfo(fontId);

		if (Graphics::FontHandle handle; m_fontAtlasManager.TryGetHandle(record.Id, handle))
			return handle;

		const Font font = m_assetManager.LoadFont(
			record.Id,
			m_assetSource.ReadBytes(record.Path),
			record.PixelSize
		);

		std::unordered_map<unsigned char, Graphics::Character> characters;
		for (const auto& [charId, glyph] : font.Glyphs)
		{
			const Graphics::TextureSpec spec
			{
				.Id = record.Id + "_" + std::to_string(charId),
				.Width = glyph.Width,
				.Height = glyph.Height,
				.Format = Graphics::TextureFormat::R,
				.MinFilter = Graphics::TextureFilter::Linear,
				.MagFilter = Graphics::TextureFilter::Linear,
				.WrapS = Graphics::TextureWrap::ClampToEdge,
				.WrapT = Graphics::TextureWrap::ClampToEdge,
				.GenerateMipmaps = false
			};

			const auto textureHandle = glyph.Data.empty() ? Graphics::TextureHandle{.Id = 0} :
				m_textureManager.Load(spec, glyph.Data.data());

			Graphics::Character character
			{
				.Texture = textureHandle,
				.Width = glyph.Width,
				.Height = glyph.Height,
				.HorizontalBearing = glyph.HorizontalBearing,
				.VerticalBearing = glyph.VerticalBearing,
				.HorizontalCursorAdvancement = glyph.HorizontalCursorAdvancement
			};

			characters.emplace(charId, character);
		}

		return m_fontAtlasManager.Load(record.Id, characters);
	}
}
