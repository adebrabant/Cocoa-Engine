#include <Graphics/TextBatch.hpp>
#include <Graphics/FontAtlasManager.hpp>
#include <Graphics/MaterialManager.hpp>
#include <Graphics/ShaderManager.hpp>
#include <Graphics/TextureManager.hpp>
#include <Graphics/RenderStatistics.hpp>
#include <Graphics/TextureSpec.hpp>
#include "Stubs/Graphics/StubGraphicsDevice.hpp"
#include <gtest/gtest.h>
#include <unordered_map>

namespace CocoaTests::Graphics
{
    TEST(TextBatch, Flush_ShouldDrawOnce_WhenGivenOneTextDrawCommand)
    {
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader",
            "vertex_source",
            "fragment_source"
        );

        const Cocoa::Graphics::TextureSpec textureSpec
        {
            .Id = "test_texture",
            .Width = 256,
            .Height = 256
        };
        constexpr uint8_t pixelData[]
        {
            255, 255, 255, 255
        };
        Cocoa::Graphics::TextureHandle textureHandle = textureManager.Load(textureSpec, pixelData);
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters =
        {
            {
                'a',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 1.0f
                }
            }
        };
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle = materialManager.Load(
            "test_material",
            shaderHandle,
            "opaque",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"a"};

        sut.Draw(fontHandle, materialHandle, input, identity, color);
        sut.Flush(identity);

        EXPECT_EQ(1, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldDrawOnce_WhenGivenDuplicateShaders)
    {
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader",
            "vertex_source",
            "fragment_source"
        );
        const Cocoa::Graphics::TextureSpec textureSpec1
        {
            .Id = "test_texture_1",
            .Width = 256,
            .Height = 256
        };
        const Cocoa::Graphics::TextureSpec textureSpec2
        {
            .Id = "test_texture_2",
            .Width = 256,
            .Height = 256
        };
        constexpr uint8_t pixelData[]
        {
            255, 255, 255, 255
        };
        Cocoa::Graphics::TextureHandle textureHandle1 = textureManager.Load(textureSpec1, pixelData);
        Cocoa::Graphics::TextureHandle textureHandle2 = textureManager.Load(textureSpec2, pixelData);
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters =
        {
            {
                'a',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle1,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 1.0f
                }
            },
            {
                'b',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle2,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 1.0f
                }
            }
        };
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle = materialManager.Load(
            "test_material",
            shaderHandle,
            "opaque",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input1{"a"};
        const std::string input2{"b"};

        sut.Draw(fontHandle, materialHandle, input1, identity, color);
        sut.Draw(fontHandle, materialHandle, input2, identity, color);
        sut.Flush(identity);

        EXPECT_EQ(1, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldDrawTwice_WhenGivenDifferentShaders)
    {
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle1 = shaderManager.Load(
            "test_shader_1",
            "vertex_source",
            "fragment_source"
        );
        const Cocoa::Graphics::ShaderHandle shaderHandle2 = shaderManager.Load(
            "test_shader_2",
            "vertex_source",
            "fragment_source"
        );
        const Cocoa::Graphics::TextureSpec textureSpec1
        {
            .Id = "test_texture_1",
            .Width = 256,
            .Height = 256
        };
        constexpr uint8_t pixelData[]
        {
            255, 255, 255, 255
        };
        Cocoa::Graphics::TextureHandle textureHandle1 = textureManager.Load(textureSpec1, pixelData);
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters =
        {
            {
                'a',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle1,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 1.0f
                }
            }
        };
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle1 = materialManager.Load(
            "test_material_1",
            shaderHandle1,
            "opaque",
            Cocoa::Core::Color { }
        );
        const Cocoa::Graphics::MaterialHandle materialHandle2 = materialManager.Load(
            "test_material_2",
            shaderHandle2,
            "opaque",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"a"};
        sut.Draw(fontHandle, materialHandle1, input, identity, color);
        sut.Draw(fontHandle, materialHandle2, input, identity, color);

        sut.Flush(identity);

        EXPECT_EQ(2, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldDrawTwice_WhenGiven33UniqueCharacters)
    {
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader_1",
            "vertex_source",
            "fragment_source"
        );
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters;
        for (auto i = 0; i < 128; ++i)
        {
            const Cocoa::Graphics::TextureSpec textureSpec
            {
                .Id = "test_texture_" + std::to_string(i),
                .Width = 256,
                .Height = 256
            };
            constexpr uint8_t pixelData[]
            {
                255, 255, 255, 255
            };
            Cocoa::Graphics::TextureHandle textureHandle = textureManager.Load(textureSpec, pixelData);
            Cocoa::Graphics::Character character
            {
                .Texture = textureHandle,
                .Width = 26,
                .Height = 26,
                .HorizontalBearing = 2,
                .VerticalBearing = 2,
                .HorizontalCursorAdvancement = 1.0f
            };

            characters.emplace(i, character);
        }
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle = materialManager.Load(
            "test_material_1",
            shaderHandle,
            "opaque",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"abcdefghijklmnopqrstuvwxyz1234567"};
        sut.Draw(fontHandle, materialHandle, input, identity, color);

        sut.Flush(identity);

        EXPECT_EQ(2, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldDrawOnce_WhenGiven32UniqueCharactersAnd1Duplicate)
    {
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader_1",
            "vertex_source",
            "fragment_source"
        );
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters;
        for (auto i = 0; i < 128; ++i)
        {
            const Cocoa::Graphics::TextureSpec textureSpec
            {
                .Id = "test_texture_" + std::to_string(i),
                .Width = 256,
                .Height = 256
            };
            constexpr uint8_t pixelData[]
            {
                255, 255, 255, 255
            };
            Cocoa::Graphics::TextureHandle textureHandle = textureManager.Load(textureSpec, pixelData);
            Cocoa::Graphics::Character character
            {
                .Texture = textureHandle,
                .Width = 26,
                .Height = 26,
                .HorizontalBearing = 2,
                .VerticalBearing = 2,
                .HorizontalCursorAdvancement = 1.0f
            };

            characters.emplace(i, character);
        }
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle = materialManager.Load(
            "test_material_1",
            shaderHandle,
            "opaque",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"abcdefghijklmnopqrstuvwxyz123456a"};
        sut.Draw(fontHandle, materialHandle, input, identity, color);

        sut.Flush(identity);

        EXPECT_EQ(1, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldDrawOnce_WhenGiven15000CharactersWithSameTexture)
    {
        constexpr int characterMaxCount = 15000;
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader",
            "vertex_source",
            "fragment_source"
        );

        const Cocoa::Graphics::TextureSpec textureSpec
        {
            .Id = "test_texture",
            .Width = 256,
            .Height = 256
        };
        constexpr uint8_t pixelData[]
        {
            255, 255, 255, 255
        };
        Cocoa::Graphics::TextureHandle textureHandle = textureManager.Load(textureSpec, pixelData);
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters =
        {
            {
                'a',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 1.0f
                }
            }
        };
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle = materialManager.Load(
            "test_material",
            shaderHandle,
            "opaque",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"a"};
        for (auto i = 0; i < characterMaxCount; ++i)
        {
            sut.Draw(fontHandle, materialHandle, input, identity, color);
        }

        sut.Flush(identity);

        EXPECT_EQ(1, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldDrawTwice_WhenGiven15001CharactersWithSameTexture)
    {
        constexpr int characterMaxCount = 15001;
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader",
            "vertex_source",
            "fragment_source"
        );

        const Cocoa::Graphics::TextureSpec textureSpec
        {
            .Id = "test_texture",
            .Width = 256,
            .Height = 256
        };
        constexpr uint8_t pixelData[]
        {
            255, 255, 255, 255
        };
        Cocoa::Graphics::TextureHandle textureHandle = textureManager.Load(textureSpec, pixelData);
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters =
        {
            {
                'a',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 1.0f
                }
            }
        };
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle = materialManager.Load(
            "test_material",
            shaderHandle,
            "opaque",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"a"};
        for (auto i = 0; i < characterMaxCount; ++i)
        {
            sut.Draw(fontHandle, materialHandle, input, identity, color);
        }

        sut.Flush(identity);

        EXPECT_EQ(2, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldDrawTwice_WhenGivenDifferentBlendModes)
    {
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader",
            "vertex_source",
            "fragment_source"
        );

        const Cocoa::Graphics::TextureSpec textureSpec
        {
            .Id = "test_texture",
            .Width = 256,
            .Height = 256
        };
        constexpr uint8_t pixelData[]
        {
            255, 255, 255, 255
        };
        Cocoa::Graphics::TextureHandle textureHandle = textureManager.Load(textureSpec, pixelData);
        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters =
        {
            {
                'a',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 1.0f
                }
            }
        };
        const Cocoa::Graphics::FontHandle fontHandle = fontManager.Load("text_font_48", characters);
        const Cocoa::Graphics::MaterialHandle materialHandle1 = materialManager.Load(
            "test_material_1",
            shaderHandle,
            "opaque",
            Cocoa::Core::Color { }
        );
        const Cocoa::Graphics::MaterialHandle materialHandle2 = materialManager.Load(
            "test_material_2",
            shaderHandle,
            "alpha",
            Cocoa::Core::Color { }
        );
        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr  Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"a"};

        sut.Draw(fontHandle, materialHandle1, input, identity, color);
        sut.Draw(fontHandle, materialHandle2, input, identity, color);

        sut.Flush(identity);

        EXPECT_EQ(2, renderStats.DrawCount);
    }

    TEST(TextBatchTests, Flush_ShouldAdvanceCursorWithoutGeneratingVertices_WhenGivenSpace)
    {
        Stubs::StubGraphicsDevice graphicsDevice;
        Cocoa::Graphics::FontAtlasManager fontManager;
        Cocoa::Graphics::MaterialManager materialManager;
        Cocoa::Graphics::ShaderManager shaderManager(graphicsDevice);
        Cocoa::Graphics::TextureManager textureManager(graphicsDevice);
        Cocoa::Graphics::RenderStatistics renderStats;
        Cocoa::Graphics::TextBatch sut(
            graphicsDevice,
            fontManager,
            materialManager,
            shaderManager,
            textureManager,
            renderStats
        );

        const Cocoa::Graphics::ShaderHandle shaderHandle = shaderManager.Load(
            "test_shader",
            "vertex_source",
            "fragment_source"
        );

        const Cocoa::Graphics::TextureSpec textureSpec
        {
            .Id = "test_texture",
            .Width = 1,
            .Height = 1
        };

        constexpr uint8_t pixelData[]{ 255, 255, 255, 255 };
        const auto textureHandle = textureManager.Load(textureSpec, pixelData);

        std::unordered_map<unsigned char, Cocoa::Graphics::Character> characters =
        {
            {
                'a',
                Cocoa::Graphics::Character
                {
                    .Texture = textureHandle,
                    .Width = 26,
                    .Height = 26,
                    .HorizontalBearing = 2,
                    .VerticalBearing = 2,
                    .HorizontalCursorAdvancement = 28.0f
                }
            },
            {
                ' ',
                Cocoa::Graphics::Character
                {
                    .Texture = { .Id = 0 },
                    .HorizontalCursorAdvancement = 8.0f
                }
            }
        };

        const auto fontHandle = fontManager.Load("test_font_48", characters);
        const auto materialHandle = materialManager.Load(
            "test_material",
            shaderHandle,
            "alpha",
            Cocoa::Core::Color{}
        );

        constexpr Cocoa::Math::Matrix4f identity = Cocoa::Math::Matrix4f::Identity();
        constexpr Cocoa::Math::Vector4f color(0.5f, 0.5f, 0.5f, 1.0f);
        const std::string input{"a a"};

        sut.Draw(fontHandle, materialHandle, input, identity, color);
        sut.Flush(identity);

        EXPECT_EQ(1, renderStats.DrawCount);
        EXPECT_EQ(8, renderStats.VertexCount);
        EXPECT_EQ(12, renderStats.IndexCount);
    }
}