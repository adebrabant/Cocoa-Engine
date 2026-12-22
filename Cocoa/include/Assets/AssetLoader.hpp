#pragma once

#include <cstdint>
#include <vector>
#include <filesystem>

struct FT_LibraryRec_;

namespace Cocoa::Assets
{
	struct Image;
	struct Font;

	class AssetLoader
	{
	public:
		AssetLoader();
		~AssetLoader();

		AssetLoader(const AssetLoader&) = delete;
		AssetLoader&& operator = (const AssetLoader&) = delete;

		AssetLoader(AssetLoader&& other) noexcept;
		AssetLoader& operator = (AssetLoader&& other) noexcept;

		[[nodiscard]] Image LoadImage(const std::filesystem::path& path) const;
		[[nodiscard]] Image LoadImage(const std::vector<std::byte>& bytes) const;
		[[nodiscard]] std::string LoadText(const std::filesystem::path& path) const;
		[[nodiscard]] std::string LoadText(const std::vector<std::byte>& bytes) const;
		[[nodiscard]] Font LoadFont(const std::vector<std::byte>& bytes, uint32_t pixelSize) const;

	private:
		void Destroy();

	private:
		FT_LibraryRec_* m_library{nullptr};
	};
}