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
        const std::string input{"testing input here"};

        sut.Draw(fontHandle, materialHandle, input, identity, color);
        sut.Flush(identity);

        EXPECT_EQ(1, renderStats.DrawCount);
    }
}