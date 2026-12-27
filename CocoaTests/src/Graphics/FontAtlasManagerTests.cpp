#include <Graphics/FontAtlasManager.hpp>
#include <Graphics/FontAtlas.hpp>
#include <gtest/gtest.h>
#include <string>
#include <unordered_map>

namespace CocoaTests::Graphics
{
    TEST(FontAtlasManagerTests, Load_ShouldReturnFontHandle_WhenProvidingValidId)
    {
        const std::string fontId{"test_font_48"};
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters;
        characters.emplace(
            'a',
            Cocoa::Graphics::Character
            {
                .Texture = Cocoa::Graphics::TextureHandle{ .Id = 1 },
                .Width = 22,
                .Height = 36,
                .HorizontalBearing = 2,
                .VerticalBearing = 26,
                .HorizontalCursorAdvancement = 27.0f,
            }
        );
        Cocoa::Graphics::FontAtlasManager sut;

        Cocoa::Graphics::FontHandle result = sut.Load(fontId, characters);

        EXPECT_EQ(1, result.Id);
    }

    TEST(FontAtlasManagerTests, Load_ShouldReturnSameFontHandle_WhenProvidingSameFontId)
    {
        const std::string fontId{"test_font_48"};
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters;
        characters.emplace(
            'a',
            Cocoa::Graphics::Character
            {
                .Texture = Cocoa::Graphics::TextureHandle{ .Id = 1 },
                .Width = 22,
                .Height = 36,
                .HorizontalBearing = 2,
                .VerticalBearing = 26,
                .HorizontalCursorAdvancement = 27.0f,
            }
        );
        Cocoa::Graphics::FontAtlasManager sut;

        Cocoa::Graphics::FontHandle result1 = sut.Load(fontId, characters);
        Cocoa::Graphics::FontHandle result2 = sut.Load(fontId, characters);

        EXPECT_EQ(result1.Id, result2.Id);
    }

    TEST(FontAtlasManagerTests, Load_ShouldReturnDifferentFontHandle_WhenProvidingDifferentFontIds)
    {
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters1;
        characters1.emplace(
            'a',
            Cocoa::Graphics::Character
            {
                .Texture = Cocoa::Graphics::TextureHandle{ .Id = 1 },
                .Width = 22,
                .Height = 36,
                .HorizontalBearing = 2,
                .VerticalBearing = 26,
                .HorizontalCursorAdvancement = 27.0f,
            }
        );
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters2;
        characters2.emplace(
            'b',
            Cocoa::Graphics::Character
            {
                .Texture = Cocoa::Graphics::TextureHandle{ .Id = 1 },
                .Width = 22,
                .Height = 36,
                .HorizontalBearing = 2,
                .VerticalBearing = 26,
                .HorizontalCursorAdvancement = 27.0f,
            }
        );
        Cocoa::Graphics::FontAtlasManager sut;

        Cocoa::Graphics::FontHandle result1 = sut.Load("test_font_48", characters1);
        Cocoa::Graphics::FontHandle result2 = sut.Load("test_font_32", characters2);

        EXPECT_NE(result1.Id, result2.Id);
    }

    TEST(FontAtlasManagerTests, Get_ShouldReturnFontAtlas_WhenProvidingValidHandle)
    {
        const std::string fontId{"test_font_48"};
        const Cocoa::Graphics::TextureHandle expectedTextureHandle{ .Id = 1};
        constexpr uint32_t expectedWidth = 22;
        constexpr uint32_t expectedHeight = 36;
        constexpr int expectedHorizontalBearing = 2;
        constexpr int expectedVerticalBearing = 26;
        constexpr float expectedHorizontalCursorAdvancement = 27.0f;
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters;
        characters.emplace(
            'a',
            Cocoa::Graphics::Character
            {
                .Texture = expectedTextureHandle,
                .Width = expectedWidth,
                .Height = expectedHeight,
                .HorizontalBearing = expectedHorizontalBearing,
                .VerticalBearing = expectedVerticalBearing,
                .HorizontalCursorAdvancement = expectedHorizontalCursorAdvancement,
            }
        );
        Cocoa::Graphics::FontAtlasManager sut;

        Cocoa::Graphics::FontHandle handle = sut.Load(fontId, characters);

        const Cocoa::Graphics::FontAtlas result = sut.Get(handle);
        auto characterResult = result.Characters.at('a');

        EXPECT_EQ(fontId, result.Id);
        EXPECT_EQ(expectedTextureHandle.Id, characterResult.Texture.Id);
        EXPECT_EQ(expectedWidth, characterResult.Width);
        EXPECT_EQ(expectedHeight, characterResult.Height);
        EXPECT_EQ(expectedHorizontalBearing, characterResult.HorizontalBearing);
        EXPECT_EQ(expectedVerticalBearing, characterResult.VerticalBearing);
        EXPECT_EQ(expectedHorizontalCursorAdvancement, characterResult.HorizontalCursorAdvancement);
    }

    TEST(FontAtlasManagerTests, Get_ShouldReturnSameFontAtlas_WhenProvidingSameHandle)
    {
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters;
        characters.emplace(
            'a',
            Cocoa::Graphics::Character
            {
                .Texture = Cocoa::Graphics::TextureHandle{ .Id = 1 },
                .Width = 22,
                .Height = 36,
                .HorizontalBearing = 2,
                .VerticalBearing = 26,
                .HorizontalCursorAdvancement = 27.0f,
            }
        );
        Cocoa::Graphics::FontAtlasManager sut;
        const Cocoa::Graphics::FontHandle handle = sut.Load("test_font_48", characters);

        const Cocoa::Graphics::FontAtlas& result1 = sut.Get(handle);
        const Cocoa::Graphics::FontAtlas& result2 = sut.Get(handle);

        EXPECT_EQ(&result1, &result2);
    }

    TEST(FontAtlasManagerTests, Get_ShouldReturnDifferentFontAtlas_WhenProvidingDifferentHandle)
    {
        Cocoa::Graphics::FontAtlasManager sut;
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters1 =
        {
            { 'a', Cocoa::Graphics::Character { } }
        };
        const Cocoa::Graphics::FontHandle handle1 = sut.Load(
            "test_font_48",
            characters1
        );
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters2 =
        {
            { 'b', Cocoa::Graphics::Character { } }
        };
        const Cocoa::Graphics::FontHandle handle2 = sut.Load(
            "test_font_32",
            characters2
        );

        const Cocoa::Graphics::FontAtlas& result1 = sut.Get(handle1);
        const Cocoa::Graphics::FontAtlas& result2 = sut.Get(handle2);

        EXPECT_NE(&result1, &result2);
    }

    TEST(FontAtlasManagerTests, Get_ShouldThrowError_WhenProvidingMissingHandle)
    {
        const Cocoa::Graphics::FontAtlasManager sut;
        constexpr Cocoa::Graphics::FontHandle handle{ .Id = 9999 };

        EXPECT_THROW(
            {
                sut.Get(handle);
            },
            std::runtime_error
        );
    }

    TEST(FontAtlasManagerTests, TryGetHandle_ShouldReturnTrueAndOutHandle_WhenIdExists)
    {
        const std::string fontId{ "test_font_48"};
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters1 =
        {
            { 'a', Cocoa::Graphics::Character { } }
        };
        Cocoa::Graphics::FontAtlasManager sut;
        const Cocoa::Graphics::FontHandle handle = sut.Load(
            fontId,
            characters1
        );
        Cocoa::Graphics::FontHandle outHandle;

        const bool result = sut.TryGetHandle(fontId, outHandle);

        EXPECT_TRUE(result);
        EXPECT_EQ(handle.Id, outHandle.Id);
    }

    TEST(FontAtlasManagerTests, TryGetHandle_ShouldReturnFalseAndOutHandle_WhenIdDoesNotExist)
    {
        Cocoa::Graphics::FontAtlasManager sut;
        Cocoa::Graphics::FontHandle outHandle;

        const bool result = sut.TryGetHandle("badId", outHandle);

        EXPECT_FALSE(result);
        EXPECT_EQ(outHandle.Id, 0);
    }
}