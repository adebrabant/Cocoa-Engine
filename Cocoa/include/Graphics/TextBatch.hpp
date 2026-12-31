#pragma once

#include "Math/Matrix4f.hpp"
#include "Math/Vector2f.hpp"
#include "Math/Vector4f.hpp"
#include "Utilities/Memory.hpp"
#include "Graphics/BlendMode.hpp"
#include "Graphics/GraphicsHandles.hpp"
#include <string>
#include <vector>
#include <array>

namespace Cocoa::Graphics
{
    class GraphicsDevice;
    class FontAtlasManager;
    class MaterialManager;
    class ShaderManager;
    class TextureManager;
    class RenderStatistics;
    class VertexArray;
    class VertexBuffer;
    class IndexBuffer;

    class TextBatch
    {
    public:
        TextBatch(
            GraphicsDevice& graphicsDevice,
            FontAtlasManager& fontAtlasManager,
            MaterialManager& materialManager,
            ShaderManager& shaderManager,
            TextureManager& textureManager,
            RenderStatistics& renderStats
        );
        ~TextBatch();

        void Draw(
            FontHandle fontHandle,
            MaterialHandle materialHandle,
            const std::string& input,
            const Math::Matrix4f& modelMatrix,
            const Math::Vector4f& color
        );
        void Flush(const Math::Matrix4f& viewProjectionMatrix);

    private:
        struct TextVertex
        {
            Math::Vector3f WorldPosition{};
            Math::Vector4f Color{};
            Math::Vector2f TexCoord{};
            uint32_t TexIndex{0};
        };
        struct CharacterDrawCommand
        {
            TextureHandle Texture{};
            std::array<TextVertex, 4> Vertices{};
        };
        struct TextDrawCommand
        {
            ShaderHandle Shader{};
            BlendMode Blend{};
            std::vector<CharacterDrawCommand> CharacterDrawCommands{};
        };
        struct TextureSlots
        {
            static constexpr uint32_t MaxCount{32};
            std::array<TextureHandle, MaxCount> Data{};
            uint32_t Count{0};
        };
        struct BatchData
        {
            ShaderHandle Shader;
            TextureSlots Textures;
            BlendMode Blend;
            std::vector<TextVertex> Vertices;
        };
        void BuildBatch(const Math::Matrix4f& viewProjectionMatrix);
        void ExecuteBatch(const BatchData& batchData, const Math::Matrix4f& viewProjectMatrix) const;
        [[nodiscard]]std::array<TextVertex, 4> BuildVertices(
            const Math::Matrix4f& modelMatrix,
            const Math::Vector4f& color,
            const Math::Vector2f& startPoint,
            float width,
            float height
        ) const;

    private:
        GraphicsDevice& m_graphicsDevice;
        FontAtlasManager& m_fontAtlasManager;
        MaterialManager& m_materialManager;
        ShaderManager& m_shaderManager;
        TextureManager& m_textureManager;
        RenderStatistics& m_renderStats;
        Unique<VertexArray> m_voa{nullptr};
        Unique<VertexBuffer> m_vbo{nullptr};
        Unique<IndexBuffer> m_ibo{nullptr};
        std::vector<TextDrawCommand> m_drawCommands;
        uint32_t m_maxCharacterCount;
    };
}