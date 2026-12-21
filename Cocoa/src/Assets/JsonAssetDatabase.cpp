#include "Assets/JsonAssetDatabase.hpp"
#include "Utilities/Threading.hpp"

#include <fstream>
#include <string>
#include <thread>
#include <array>
#include <exception>
#include <filesystem>
#include <nlohmann/json.hpp>
#include <utility>

namespace Cocoa::Assets
{
	JsonAssetDatabase::JsonAssetDatabase(std::filesystem::path  metadataPath) :
		m_metadataPath(std::move(metadataPath)),
		m_textureRecords(),
		m_shaderRecords(),
		m_materialRecords(),
		m_spriteRecords(),
		m_fontRecords()
	{
		std::array<std::exception_ptr, 5> errors;
		std::thread textureWorker;
		std::thread shaderWorker;
		std::thread materialWorker;
		std::thread spriteWorker;
		std::thread fontWorker;

		try
		{
			textureWorker = StartThread(
				[this]{LoadTextureRecords();},
				errors[0]
			);

			shaderWorker = StartThread(
				[this]{LoadShaderRecords();},
				errors[1]
			);

			materialWorker = StartThread(
				[this]{LoadMaterialRecords();},
				errors[2]
			);

			spriteWorker = StartThread(
				[this]{LoadSpriteRecords();},
				errors[3]
			);

			fontWorker = StartThread(
				[this]{LoadFontRecords();},
				errors[4]
			);
		}
		catch (...)
		{
			SafeJoin(textureWorker);
			SafeJoin(shaderWorker);
			SafeJoin(materialWorker);
			SafeJoin(spriteWorker);
			SafeJoin(fontWorker);
			throw;
		}

		SafeJoin(textureWorker);
		SafeJoin(shaderWorker);
		SafeJoin(materialWorker);
		SafeJoin(spriteWorker);
		SafeJoin(fontWorker);

		for (const std::exception_ptr& error : errors)
		{
			if (error)
			{
				std::rethrow_exception(error);
			}
		}
	}

	const TextureRecord& JsonAssetDatabase::GetTextureInfo(const std::string& id) const
	{
		const auto it = m_textureRecords.find(id);

		if (it == m_textureRecords.end())
		{
			throw std::runtime_error(
				"No Texture records found with the texture id: " +
				id
			);
		}

		return it->second;
	}

	const ShaderRecord& JsonAssetDatabase::GetShaderInfo(const std::string& id) const
	{
		const auto it = m_shaderRecords.find(id);

		if (it == m_shaderRecords.end())
		{
			throw std::runtime_error(
				"No Shader records found with the texture id: " +
				id
			);
		}

		return it->second;
	}

	const MaterialRecord& JsonAssetDatabase::GetMaterialInfo(const std::string& id) const
	{
		const auto it = m_materialRecords.find(id);

		if (it == m_materialRecords.end())
		{
			throw std::runtime_error(
				"No Material records found with the material id: " +
				id
			);
		}

		return it->second;
	}

	const SpriteRecord& JsonAssetDatabase::GetSpriteInfo(const std::string& id) const
	{
		const auto it = m_spriteRecords.find(id);

		if (it == m_spriteRecords.end())
		{
			throw std::runtime_error(
				"No Sprite records found with the sprite id:" +
				id
			);
		}

		return it->second;
	}

	const FontRecord& JsonAssetDatabase::GetFontInfo(const std::string& id) const
	{
		const auto it = m_fontRecords.find(id);

		if (it == m_fontRecords.end())
		{
			throw std::runtime_error(
				"No Font records found with the fdont id:" +
				id
			);
		}

		return it->second;
	}

	void JsonAssetDatabase::LoadTextureRecords()
	{
		auto texturesPath = m_metadataPath / "textures.json";
		std::ifstream file(texturesPath);
		if (!file)
		{
			throw std::runtime_error("Failed to open texture metadata file: " +
				texturesPath.string()
			);
		}

		nlohmann::json data = nlohmann::json::parse(file);

		for (auto& [id, textureJson] : data.items())
		{
			TextureRecord record
			{
				.Id = id,
				.Path = textureJson.at("path").get<std::string>(),
				.Format = textureJson.at("format").get<std::string>(),
				.MinFilter = textureJson.at("minFilter").get<std::string>(),
				.MagFilter = textureJson.at("magFilter").get<std::string>(),
				.WrapS = textureJson.at("wrapS").get<std::string>(),
				.WrapT = textureJson.at("wrapT").get<std::string>(),
				.GenerateMipmaps = textureJson.at("generateMipmaps").get<bool>()
			};

			m_textureRecords[id] = record;
		}
	}

	void JsonAssetDatabase::LoadShaderRecords()
	{
		auto shadersPath = m_metadataPath / "shaders.json";
		std::ifstream file(shadersPath);
		if (!file)
		{
			throw std::runtime_error("Failed to open shaders metadata file: " +
				shadersPath.string()
			);
		}

		nlohmann::json data = nlohmann::json::parse(file);

		for (auto& [id, shaderJson] : data.items())
		{
			ShaderRecord record
			{
				.Id = id,
				.VertexPath = shaderJson.at("vertexPath").get<std::string>(),
				.FragmentPath = shaderJson.at("fragmentPath").get<std::string>(),
			};

			m_shaderRecords[id] = record;
		}
	}

	void JsonAssetDatabase::LoadMaterialRecords()
	{
		auto materialsPath = m_metadataPath / "materials.json";
		std::ifstream file(materialsPath);
		if (!file)
		{
			throw std::runtime_error("Failed to open materials metadata file: " +
				materialsPath.string()
			);
		}

		nlohmann::json data = nlohmann::json::parse(file);

		for (auto& [id, materialJson] : data.items())
		{
			MaterialRecord record
			{
				.Id = id,
				.ShaderId = materialJson.at("shader").get<std::string>(),
				.BlendMode = materialJson.at("blendMode").get<std::string>(),
				.Tint = Core::Color
				{
					materialJson.at("tint").at(0).get<float>(),
					materialJson.at("tint").at(1).get<float>(),
					materialJson.at("tint").at(2).get<float>(),
					materialJson.at("tint").at(3).get<float>()
				}
			};

			m_materialRecords[id] = record;
		}
	}

	void JsonAssetDatabase::LoadSpriteRecords()
	{
		auto spritesPath = m_metadataPath / "sprites.json";
		std::ifstream file(spritesPath);
		if (!file)
		{
			throw std::runtime_error("Failed to open sprites metadata file: " +
				spritesPath.string()
			);
		}

		nlohmann::json data = nlohmann::json::parse(file);

		for (auto& [id, spriteJson] : data.items())
		{
			SpriteRecord record
			{
				.Id = id,
				.TextureId = spriteJson.at("texture").get<std::string>(),
				.MinPixel = Math::Vector2f
				{
					spriteJson.at("minPixel").at(0).get<float>(),
					spriteJson.at("minPixel").at(1).get<float>()
				},
				.MaxPixel = Math::Vector2f
				{
					spriteJson.at("maxPixel").at(0).get<float>(),
					spriteJson.at("maxPixel").at(1).get<float>()
				}
			};

			m_spriteRecords[id] = record;
		}
	}

	void JsonAssetDatabase::LoadFontRecords()
	{
		const auto fontsPath = m_metadataPath / "fonts.json";
		std::ifstream file(fontsPath);
		if (!file)
		{
			throw std::runtime_error("Failed to open fonts metadata file: " +
				fontsPath.string()
			);
		}

		nlohmann::json data = nlohmann::json::parse(file);

		for (const auto& [id, fontJson] : data.items())
		{
			FontRecord record
			{
				.Id = id,
				.Path = fontJson.at("path").get<std::string>(),
				.PixelSize = fontJson.at("pixelSize").get<uint32_t>()
			};

			m_fontRecords[id] = record;
		}
	}
}
