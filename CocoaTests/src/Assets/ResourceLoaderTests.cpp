#include <Assets/ResourceLoader.hpp>
#include <Assets/JsonAssetDatabase.hpp>
#include <Assets/FilesystemAssetSource.hpp>
#include <Assets/AssetManager.hpp>
#include <Graphics/ShaderManager.hpp>
#include <Graphics/TextureManager.hpp>
#include <Graphics/MaterialManager.hpp>
#include <Graphics/SpriteManager.hpp>
#include <Graphics/GraphicsHandles.hpp>
#include <Graphics/FontAtlasManager.hpp>
#include "Stubs/Graphics/StubGraphicsDevice.hpp"

#include <gtest/gtest.h>
#include <string>
#include <filesystem>

namespace CocoaTests::Assets
{
	const std::filesystem::path testMetadataPath = "TestData/Metadata";
	const std::filesystem::path testResourcePath = "TestData/Resources";

	TEST(ResourceLoaderTests, LoadTexture_ShouldReturnTextureHandle_WhenProvidingAssetTextureId)
	{
		Cocoa::Assets::JsonAssetDatabase jsonDatabase(testMetadataPath);
		Cocoa::Assets::FilesystemAssetSource assetSource(testResourcePath);
		Cocoa::Assets::AssetManager assetManager;
		Stubs::StubGraphicsDevice stubGraphicsDevice;
		Cocoa::Graphics::TextureManager textureManager(stubGraphicsDevice);
		Cocoa::Graphics::ShaderManager shaderManager(stubGraphicsDevice);
		Cocoa::Graphics::MaterialManager materialManager;
		Cocoa::Graphics::SpriteManager spriteManager;
		Cocoa::Graphics::FontAtlasManager fontAtlasManger;
		Cocoa::Assets::ResourceLoader sut(
			jsonDatabase,
			assetSource,
			assetManager,
			textureManager,
			shaderManager,
			materialManager,
			spriteManager,
			fontAtlasManger
		);

		Cocoa::Graphics::TextureHandle result = sut.LoadTexture("dummy_idle1");

		EXPECT_EQ(1, result.Id);
	}

	TEST(ResourceLoaderTests, LoadShader_ShouldReturnShaderHandle_WhenProvidingShaderId)
	{
		Cocoa::Assets::JsonAssetDatabase jsonDatabase(testMetadataPath);
		Cocoa::Assets::FilesystemAssetSource assetSource(testResourcePath);
		Cocoa::Assets::AssetManager assetManager;
		Stubs::StubGraphicsDevice stubGraphicsDevice;
		Cocoa::Graphics::TextureManager textureManager(stubGraphicsDevice);
		Cocoa::Graphics::ShaderManager shaderManager(stubGraphicsDevice);
		Cocoa::Graphics::MaterialManager materialManager;
		Cocoa::Graphics::SpriteManager spriteManager;
		Cocoa::Graphics::FontAtlasManager fontAtlasManger;
		Cocoa::Assets::ResourceLoader sut(
			jsonDatabase,
			assetSource,
			assetManager,
			textureManager,
			shaderManager,
			materialManager,
			spriteManager,
			fontAtlasManger
		);

		Cocoa::Graphics::ShaderHandle result = sut.LoadShader("dummy_shader");

		EXPECT_EQ(1, result.Id);
	}

	TEST(ResourceLoaderTests, LoadMaterial_ShouldReturnMaterialHandle_WhenProvidingMaterialId)
	{
		Cocoa::Assets::JsonAssetDatabase jsonDatabase(testMetadataPath);
		Cocoa::Assets::FilesystemAssetSource assetSource(testResourcePath);
		Cocoa::Assets::AssetManager assetManager;
		Stubs::StubGraphicsDevice stubGraphicsDevice;
		Cocoa::Graphics::TextureManager textureManager(stubGraphicsDevice);
		Cocoa::Graphics::ShaderManager shaderManager(stubGraphicsDevice);
		Cocoa::Graphics::MaterialManager materialManager;
		Cocoa::Graphics::SpriteManager spriteManager;
		Cocoa::Graphics::FontAtlasManager fontAtlasManger;
		Cocoa::Assets::ResourceLoader sut(
			jsonDatabase,
			assetSource,
			assetManager,
			textureManager,
			shaderManager,
			materialManager,
			spriteManager,
			fontAtlasManger
		);

		Cocoa::Graphics::MaterialHandle result = sut.LoadMaterial("dummy_material");

		EXPECT_EQ(1, result.Id);
	}

	TEST(ResourceLoaderTests, LoadSprite_ShouldReturnSpriteHandle_WhenProvidingSpriteId)
	{
		Cocoa::Assets::JsonAssetDatabase jsonDatabase(testMetadataPath);
		Cocoa::Assets::FilesystemAssetSource assetSource(testResourcePath);
		Cocoa::Assets::AssetManager assetManager;
		Stubs::StubGraphicsDevice stubGraphicsDevice;
		Cocoa::Graphics::TextureManager textureManager(stubGraphicsDevice);
		Cocoa::Graphics::ShaderManager shaderManager(stubGraphicsDevice);
		Cocoa::Graphics::MaterialManager materialManager;
		Cocoa::Graphics::SpriteManager spriteManager;
		Cocoa::Graphics::FontAtlasManager fontAtlasManger;
		Cocoa::Assets::ResourceLoader sut(
			jsonDatabase,
			assetSource,
			assetManager,
			textureManager,
			shaderManager,
			materialManager,
			spriteManager,
			fontAtlasManger
		);

		const Cocoa::Graphics::SpriteHandle result = sut.LoadSprite("dummy_sprite");

		EXPECT_EQ(1, result.Id);
	}

	TEST(ResourceLoaderTests, LoadFont_ShouldReturnFontHandle_WhenProvidingFontId)
	{
		Cocoa::Assets::JsonAssetDatabase jsonDatabase(testMetadataPath);
		Cocoa::Assets::FilesystemAssetSource assetSource(testResourcePath);
		Cocoa::Assets::AssetManager assetManager;
		Stubs::StubGraphicsDevice stubGraphicsDevice;
		Cocoa::Graphics::TextureManager textureManager(stubGraphicsDevice);
		Cocoa::Graphics::ShaderManager shaderManager(stubGraphicsDevice);
		Cocoa::Graphics::MaterialManager materialManager;
		Cocoa::Graphics::SpriteManager spriteManager;
		Cocoa::Graphics::FontAtlasManager fontAtlasManger;
		Cocoa::Assets::ResourceLoader sut(
			jsonDatabase,
			assetSource,
			assetManager,
			textureManager,
			shaderManager,
			materialManager,
			spriteManager,
			fontAtlasManger
		);

		const Cocoa::Graphics::FontHandle result = sut.LoadFont("roboto_regular_48");
		const Cocoa::Graphics::FontAtlas fontAtlasResult = fontAtlasManger.Get(result);

		EXPECT_EQ(1, result.Id);
		EXPECT_NE(0, fontAtlasResult.Characters.at('a').Texture.Id);
		EXPECT_NE(0, fontAtlasResult.Characters.at('b').Texture.Id);
		EXPECT_NE(fontAtlasResult.Characters.at('a').Texture.Id, fontAtlasResult.Characters.at('b').Texture.Id);
	}
}