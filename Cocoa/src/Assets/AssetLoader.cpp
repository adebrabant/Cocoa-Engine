#include "Assets/AssetLoader.hpp"
#include "Assets/Image.hpp"
#include "Assets/Font.hpp"

#include "iostream"
#include <string>
#include <sstream>
#include <fstream>
#define STB_IMAGE_IMPLEMENTATION
#include <cstring>
#include <stb_image.h>
#include <ft2build.h>
#include FT_FREETYPE_H

namespace Cocoa::Assets
{
	AssetLoader::AssetLoader()
	{
		// setting image origins to match engines bottom-left origin
		stbi_set_flip_vertically_on_load(true);
		if (FT_Init_FreeType(&m_library) != 0)
		{
			throw std::runtime_error("An error occurred during library initialization!");
		}
	}

	AssetLoader::~AssetLoader()
	{
		Destroy();
	}

	AssetLoader::AssetLoader(AssetLoader&& other) noexcept :
		m_library(other.m_library)
	{
		other.m_library = nullptr;
	}

	AssetLoader& AssetLoader::operator=(AssetLoader&& other) noexcept
	{
		if (this == &other)
			return *this;

		Destroy();
		m_library = other.m_library;
		other.m_library = nullptr;

		return *this;
	}

	Image AssetLoader::LoadImage(const std::filesystem::path& path) const
	{
		Image image;
		int width = 0;
		int height = 0;
		int channels = 0;

		unsigned char* data = stbi_load(
			path.string().c_str(),
			&width,
			&height,
			&channels,
			4
		);

		if (!data)
		{
			return image;
		}

		image.Width = width;
		image.Height = height;
		image.Channels = 4;

		const size_t size = static_cast<size_t>(width) * height * 4;

		image.Pixels.resize(size);
		std::memcpy(image.Pixels.data(), data, size);

		stbi_image_free(data);

		return image;
	}

	Image AssetLoader::LoadImage(const std::vector<std::byte>& bytes) const
	{
		Image image;
		int width = 0;
		int height = 0;
		int channels = 0;

		unsigned char* data = stbi_load_from_memory(
			reinterpret_cast<const unsigned char*>(bytes.data()),
			static_cast<int>(bytes.size()),
			&width,
			&height,
			&channels,
			4
		);

		if (!data)
		{
			return image;
		}

		image.Width = width;
		image.Height = height;
		image.Channels = 4;

		const size_t size = static_cast<size_t>(width) * height * 4;

		image.Pixels.resize(size);
		std::memcpy(image.Pixels.data(), data, size);

		stbi_image_free(data);

		return image;
	}

	std::string AssetLoader::LoadText(const std::filesystem::path& path) const
	{
		std::ifstream file(path, std::ios::in | std::ios::binary);

		if (!file)
		{
			throw std::runtime_error("Failed to open text file: " +
				path.string()
			);
		}

		std::ostringstream contents;
		contents << file.rdbuf();

		return contents.str();
	}

	std::string AssetLoader::LoadText(const std::vector<std::byte>& bytes) const
	{
		if (bytes.empty())
			return std::string();

		return std::string(
			reinterpret_cast<const char*>(bytes.data()),
			bytes.size()
		);
	}

	Font AssetLoader::LoadFont(const std::vector<std::byte>& bytes, const uint32_t pixelSize) const
	{
		FT_Face face;
		auto error = FT_New_Memory_Face(
			m_library,
			reinterpret_cast<const FT_Byte*>(bytes.data()),
			static_cast<FT_Long>(bytes.size()),
			0,
			&face
		);
		if (error == FT_Err_Unknown_File_Format)
		{
			throw std::runtime_error("The font format file supplied is not supported!");
		}
		else if (error)
		{
			throw std::runtime_error("File could not be opened or is broken!");
		}

		error = FT_Set_Pixel_Sizes(face, 0, pixelSize);
		if (error)
		{
			FT_Done_Face(face);
			throw std::runtime_error("Failed to set Pixel Size: " +
				std::to_string(pixelSize)
			);
		}

		Font font;
		for (unsigned char c = 0; c < 128; ++c)
		{
			if (FT_Load_Char(face, c, FT_LOAD_RENDER))
			{
				std::cout << "ERROR::FREETYTPE: Failed to load Glyph" << std::endl;
				continue;
			}

			 Glyph newGlyph {
			 	.Width = face->glyph->bitmap.width,
			 	.Height = face->glyph->bitmap.rows,
			 	.HorizontalBearing = face->glyph->bitmap_left,
			 	.VerticalBearing = face->glyph->bitmap_top,
			 	// convert FreeType's 26.6 fixed-point advance to pixels, preserving fractional precision
			 	.HorizontalCursorAdvancement = static_cast<float>(face->glyph->advance.x)/64.0f,
			};

			const size_t size = static_cast<size_t>(face->glyph->bitmap.width) * face->glyph->bitmap.rows;
			if (size > 0)
			{
				newGlyph.Data.resize(size);
				const auto lastRowOffset = size - face->glyph->bitmap.width;
				for (auto i = 0; i < face->glyph->bitmap.rows; ++i)
				{
					// calculate the destination row offset without padding
					const auto destinationOffset = lastRowOffset - (i * face->glyph->bitmap.width);
					// calculate the source row offset accounting for padding
					const auto srcOffset = i * face->glyph->bitmap.pitch;
					// copy the glyph row into tightly packed memory, excluding padding bytes
					// and reversing the row order to match the engines bottom-left origin
					std::memcpy(
						newGlyph.Data.data() + destinationOffset,
						face->glyph->bitmap.buffer + srcOffset,
						face->glyph->bitmap.width
					);
				}
			}

			font.Glyphs[c] = newGlyph;
		}

		FT_Done_Face(face);

		return font;
	}

	void AssetLoader::Destroy()
	{
		if (m_library)
		{
			FT_Done_FreeType(m_library);
			m_library = nullptr;
		}
	}
}
