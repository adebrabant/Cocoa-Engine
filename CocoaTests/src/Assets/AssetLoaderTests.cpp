#include <Assets/AssetLoader.hpp>
#include <Assets/Image.hpp>
#include <Assets/Font.hpp>
#include "Helpers/TestFileReader.hpp"

#include <gtest/gtest.h>
#include <filesystem>
#include <stdexcept>
#include <string>
#include <vector>

namespace CocoaTests::Assets
{
    TEST(AssetLoaderTests, LoadText_ShouldReturnContents_WhenFileExists)
    {
        Cocoa::Assets::AssetLoader sut;
        const std::filesystem::path path =
            "TestData/Resources/Texts/sample.txt";

        const std::string result = sut.LoadText(path);

        EXPECT_EQ(result, "Hello from AssetLoader test.");
    }

    TEST(AssetLoaderTests, LoadText_ShouldReturnContents_WhenBytesExist)
    {
        Cocoa::Assets::AssetLoader sut;
        std::vector<std::byte> bytes = Helpers::ReadFileBytes(
            "TestData/Resources/Texts/sample.txt");

        const std::string result = sut.LoadText(bytes);

        EXPECT_EQ(result, "Hello from AssetLoader test.");
    }

    TEST(AssetLoaderTests, LoadText_ShouldReturnEmptyContents_WhenBytesAreEmpty)
    {
        Cocoa::Assets::AssetLoader sut;
        std::vector<std::byte> bytes;

        const std::string result = sut.LoadText(bytes);

        EXPECT_EQ(result, "");
    }

    TEST(AssetLoaderTests, LoadText_ShouldThrowError_WhenFileDoesNotExist)
    {
        Cocoa::Assets::AssetLoader sut;
        const std::filesystem::path path =
            "TestData/Resources/Texts/missing.txt";

        EXPECT_THROW(
            {
                auto value = sut.LoadText(path);
            },
            std::runtime_error
        );
    }

    TEST(AssetLoaderTests, LoadImage_ShouldReturnImage_WhenFileExists)
    {
        Cocoa::Assets::AssetLoader sut;
        const std::filesystem::path path =
            "TestData/Resources/Images/test.png";

        const Cocoa::Assets::Image result = sut.LoadImage(path);

        EXPECT_GT(result.Width, 0);
        EXPECT_GT(result.Height, 0);
        EXPECT_EQ(result.Channels, 4);
        EXPECT_FALSE(result.Pixels.empty());
    }

    TEST(AssetLoaderTests, LoadImage_ShouldReturnEmptyImage_WhenFileDoesNotExist)
    {
        Cocoa::Assets::AssetLoader sut;
        const std::filesystem::path path =
            "TestData/Resources/Images/missing.png";

        const Cocoa::Assets::Image result = sut.LoadImage(path);

        EXPECT_EQ(result.Width, 0);
        EXPECT_EQ(result.Height, 0);
        EXPECT_EQ(result.Channels, 4);
        EXPECT_TRUE(result.Pixels.empty());
    }

    TEST(AssetLoaderTests, LoadImage_ShouldSetPixelSize_WhenFileExists)
    {
        Cocoa::Assets::AssetLoader sut;
        const std::filesystem::path path =
            "TestData/Resources/Images/test.png";

        const Cocoa::Assets::Image result = sut.LoadImage(path);

        const size_t expectedSize =
            static_cast<size_t>(result.Width) *
            static_cast<size_t>(result.Height) *
            4;

        EXPECT_EQ(result.Pixels.size(), expectedSize);
    }

    TEST(AssetLoaderTests, LoadImage_ShouldForceFourChannels_WhenLoadingImage)
    {
        Cocoa::Assets::AssetLoader sut;
        const std::filesystem::path path =
            "TestData/Resources/Images/test.png";

        const Cocoa::Assets::Image result = sut.LoadImage(path);

        EXPECT_EQ(result.Channels, 4);
    }

    TEST(AssetLoaderTests, LoadImage_ShouldReturnImage_WhenBytesExist)
    {
        Cocoa::Assets::AssetLoader sut;
        std::vector<std::byte> bytes = Helpers::ReadFileBytes(
            "TestData/Resources/Images/test.png");

        const Cocoa::Assets::Image result = sut.LoadImage(bytes);

        EXPECT_GT(result.Width, 0);
        EXPECT_GT(result.Height, 0);
        EXPECT_EQ(result.Channels, 4);
        EXPECT_FALSE(result.Pixels.empty());
    }

    TEST(AssetLoaderTests, LoadImage_ShouldReturnEmptyImage_WhenBytesAreEmpty)
    {
        Cocoa::Assets::AssetLoader sut;
        std::vector<std::byte> bytes;

        const Cocoa::Assets::Image result = sut.LoadImage(bytes);

        EXPECT_EQ(result.Width, 0);
        EXPECT_EQ(result.Height, 0);
        EXPECT_EQ(result.Channels, 4);
        EXPECT_TRUE(result.Pixels.empty());
    }

    TEST(AssetLoaderTests, LoadImage_ShouldSetPixelSize_WhenBytesExist)
    {
        Cocoa::Assets::AssetLoader sut;
        std::vector<std::byte> bytes = Helpers::ReadFileBytes(
            "TestData/Resources/Images/test.png");

        const Cocoa::Assets::Image result = sut.LoadImage(bytes);

        const size_t expectedSize =
            static_cast<size_t>(result.Width) *
            static_cast<size_t>(result.Height) *
            4;

        EXPECT_EQ(result.Pixels.size(), expectedSize);
    }

    TEST(AssetLoaderTests, LoadImage_ShouldForceFourChannels_WhenLoadingImageFromBytes)
    {
        Cocoa::Assets::AssetLoader sut;
        std::vector<std::byte> bytes = Helpers::ReadFileBytes(
            "TestData/Resources/Images/test.png");

        const Cocoa::Assets::Image result = sut.LoadImage(bytes);

        EXPECT_EQ(result.Channels, 4);
    }

    TEST(AssetLoaderTests, LoadFont_ShouldReturnFont_WhenGivenBytesAndPixelSize)
    {
        const Cocoa::Assets::AssetLoader sut;
        const std::vector<std::byte> bytes = Helpers::ReadFileBytes(
            "TestData/Resources/Fonts/Roboto-Regular.ttf");

        const Cocoa::Assets::Font result = sut.LoadFont(bytes, 48);
        const Cocoa::Assets::Glyph glyphResult = result.Glyphs.at('g');

        EXPECT_EQ(128, result.Glyphs.size());
        EXPECT_EQ(22, glyphResult.Width);
        EXPECT_EQ(36, glyphResult.Height);
        EXPECT_EQ(792, glyphResult.Data.size());
        EXPECT_EQ(2, glyphResult.HorizontalBearing);
        EXPECT_EQ(26, glyphResult.VerticalBearing);
        EXPECT_EQ(27.0f, glyphResult.HorizontalCursorAdvancement);
    }
}