#include "Graphics/TextBatch.hpp"
#include "Graphics/TextBatch.hpp"
#include "Graphics/GraphicsDevice.hpp"
#include "Graphics/FontAtlasManager.hpp"
#include "Graphics/TextureManager.hpp"
#include "Graphics/RenderStatistics.hpp"
#include "Graphics/VertexArray.hpp"
#include "Graphics/VertexBuffer.hpp"
#include "Graphics/IndexBuffer.hpp"
#include "Graphics/BufferLayout.hpp"
#include "Graphics/MaterialManager.hpp"
#include "Graphics/ShaderManager.hpp"
#include "Graphics/FontAtlas.hpp"
#include "Graphics/Shader.hpp"
#include "Graphics/Texture2D.hpp"

namespace Cocoa::Graphics
{
    TextBatch::TextBatch(
        GraphicsDevice& graphicsDevice,
        FontAtlasManager& fontAtlasManager,
        MaterialManager& materialManager,
        ShaderManager& shaderManager,
        TextureManager& textureManager,
        RenderStatistics& renderStats)
    :
        m_graphicsDevice(graphicsDevice),
        m_fontAtlasManager(fontAtlasManager),
        m_materialManager(materialManager),
        m_shaderManager(shaderManager),
        m_textureManager(textureManager),
        m_renderStats(renderStats),
        m_drawCommands(),
        m_maxCharacterCount(15000)
    {
        const uint32_t maxVertices{ m_maxCharacterCount * 4 };
        const uint32_t maxIndices{ m_maxCharacterCount * 6 };
        const auto textIndices = new uint32_t[maxIndices];
        uint32_t offset{ 0 };
        for (uint32_t i = 0; i < maxIndices; i += 6)
        {
            textIndices[i + 0] = offset + 0;
            textIndices[i + 1] = offset + 1;
            textIndices[i + 2] = offset + 2;

            textIndices[i + 3] = offset + 2;
            textIndices[i + 4] = offset + 3;
            textIndices[i + 5] = offset + 0;

            offset += 4;
        }

        const BufferLayout layout =
        {
            { 0, ShaderDataType::Float3, "a_WorldPosition" },
            { 1, ShaderDataType::Float4, "a_Color" },
            { 2, ShaderDataType::Float2, "a_TexCoord" },
            { 3, ShaderDataType::UInt, "a_TexIndex" },
        };

        m_voa = m_graphicsDevice.CreateVertexArray();
        m_vbo = m_graphicsDevice.CreateVertexBuffer(maxVertices * sizeof(TextVertex), layout);
        m_ibo = m_graphicsDevice.CreateIndexBuffer(textIndices, maxIndices);
        m_voa->AddVertexBuffer(*m_vbo);
        m_voa->SetIndexBuffer(*m_ibo);

        delete[] textIndices;
    }

    TextBatch::~TextBatch() = default;

    void TextBatch::Draw(
        const FontHandle fontHandle,
        const MaterialHandle materialHandle,
        const std::string& input,
        const Math::Matrix4f& modelMatrix,
        const Math::Vector4f& color)
    {
        const Material& material = m_materialManager.Get(materialHandle);
        const FontAtlas& font = m_fontAtlasManager.Get(fontHandle);
        const Math::Vector4f tintedColor = color.ComponentWiseMultiply(
            { material.Tint.R, material.Tint.G, material.Tint.B, material.Tint.A }
        );
        std::vector<CharacterDrawCommand> characterDrawCommands{};
        float currentCursor{ 0.0f };
        for (const auto& letter : input)
        {
            const auto& character = font.Characters.at(letter);
            if (character.Texture.Id > 0)
            {
                auto xPosition = currentCursor + static_cast<float>(character.HorizontalBearing);
                auto yPosition = static_cast<float>(character.VerticalBearing) - static_cast<float>(character.Height);
                characterDrawCommands.emplace_back(
                    character.Texture,
                    BuildVertices(
                        modelMatrix,
                        tintedColor,
                        { xPosition, yPosition},
                        static_cast<float>(character.Width),
                        static_cast<float>(character.Height)
                    )
                );
            }

            currentCursor += character.HorizontalCursorAdvancement;
        }

        if (characterDrawCommands.empty())
            return;

        m_drawCommands.emplace_back(
            material.Shader,
            material.Blend,
            std::move(characterDrawCommands)
        );
    }

    void TextBatch::Flush(const Math::Matrix4f& viewProjectionMatrix)
    {
        if (m_drawCommands.empty())
            return;

        BuildBatch(viewProjectionMatrix);

        m_drawCommands.clear();
        m_renderStats.BatchFlushCount++;
    }

    void TextBatch::BuildBatch(const Math::Matrix4f& viewProjectionMatrix)
    {
        uint32_t batchCounter{ 0 };
        BatchData batchData
        {
            .Shader = m_drawCommands[0].Shader,
            .Blend = m_drawCommands[0].Blend,
        };
        for (TextDrawCommand& textCommand : m_drawCommands)
        {
            for (CharacterDrawCommand& characterCommand : textCommand.CharacterDrawCommands)
            {
                auto texSlotActiveEnd = batchData.Textures.Data.begin() + batchData.Textures.Count;
                auto texSlotIterator = std::find_if(
                    batchData.Textures.Data.begin(),
                    texSlotActiveEnd,
                    [&](const TextureHandle& textureHandle)
                    {
                        return textureHandle.Id == characterCommand.Texture.Id;
                    }
                );

                if (textCommand.Shader.Id != batchData.Shader.Id ||
                    textCommand.Blend != batchData.Blend ||
                    (texSlotIterator == texSlotActiveEnd && batchData.Textures.Count == TextureSlots::MaxCount) ||
                    batchCounter == m_maxCharacterCount)
                {
                    ExecuteBatch(batchData, viewProjectionMatrix);
                    batchCounter = 0;
                    batchData.Textures.Count = 0;
                    batchData.Vertices.clear();
                    texSlotActiveEnd = batchData.Textures.Data.begin();
                    texSlotIterator = texSlotActiveEnd;
                    batchData.Shader = textCommand.Shader;
                    batchData.Blend = textCommand.Blend;
                }

                uint32_t currentTexSlotIndex;
                if (texSlotIterator == texSlotActiveEnd)
                {
                    currentTexSlotIndex = batchData.Textures.Count;
                    batchData.Textures.Data[batchData.Textures.Count] = characterCommand.Texture;
                    batchData.Textures.Count++;
                }
                else
                {
                    currentTexSlotIndex = static_cast<uint32_t>(
                        texSlotIterator - batchData.Textures.Data.begin()
                    );
                }

                for (auto& vertex : characterCommand.Vertices)
                {
                    vertex.TexIndex = currentTexSlotIndex;
                }

                batchData.Vertices.insert(
                    batchData.Vertices.end(),
                    characterCommand.Vertices.begin(),
                    characterCommand.Vertices.end()
                );
                batchCounter++;
            }
        }

        if (!batchData.Vertices.empty())
        {
            ExecuteBatch(batchData, viewProjectionMatrix);
            batchData.Vertices.clear();
        }
    }

    void TextBatch::ExecuteBatch(const BatchData& batchData, const Math::Matrix4f& viewProjectMatrix) const
    {
        const Shader& shader = m_shaderManager.Get(batchData.Shader);
        std::array<int, TextureSlots::MaxCount> samplerUnits{};
        for (uint32_t i = 0; i < TextureSlots::MaxCount; ++i)
        {
            samplerUnits[i] = static_cast<int>(i);
        }

        m_graphicsDevice.SetBlendMode(batchData.Blend);
        m_vbo->SetData(
            batchData.Vertices.data(),
            static_cast<uint32_t>(batchData.Vertices.size() * sizeof(TextVertex))
        );
        shader.Bind();
        shader.SetMatrix4("u_ViewProjectionMatrix", viewProjectMatrix);
        shader.SetIntArray(
            "u_Textures",
            samplerUnits.data(),
            samplerUnits.size()
        );

        for (uint32_t i = 0; i < batchData.Textures.Count; ++i)
        {
            const Texture2D& texture = m_textureManager.Get(batchData.Textures.Data[i]);
            texture.Bind(i);
        }

        const auto textCount = static_cast<uint32_t>(batchData.Vertices.size() / 4);
        const uint32_t indexCount = textCount * 6;
        m_graphicsDevice.DrawIndexed(*m_voa, indexCount);
        shader.Unbind();

        m_renderStats.VertexCount += textCount * 4;
        m_renderStats.IndexCount += indexCount;
        m_renderStats.DrawCount++;
    }

    std::array<TextBatch::TextVertex, 4> TextBatch::BuildVertices(
        const Math::Matrix4f& modelMatrix,
        const Math::Vector4f& color,
        const Math::Vector2f& startPoint,
        const float width,
        const float height) const
    {
        const Math::Vector4f worldBottomLeft =
            modelMatrix * Math::Vector4f{ startPoint.X, startPoint.Y, 0.0f, 1.0f };

        const Math::Vector4f worldBottomRight =
            modelMatrix * Math::Vector4f{ startPoint.X + width, startPoint.Y, 0.0f, 1.0f };

        const Math::Vector4f worldTopRight =
            modelMatrix * Math::Vector4f{ startPoint.X + width, startPoint.Y + height, 0.0f, 1.0f };

        const Math::Vector4f worldTopLeft =
            modelMatrix * Math::Vector4f{ startPoint.X, startPoint.Y + height, 0.0f, 1.0f };

        return{
            // Bottom-Left
            TextVertex
            {
                .WorldPosition = { worldBottomLeft.X, worldBottomLeft.Y, worldBottomLeft.Z },
                .Color = color,
                .TexCoord = { 0.0f, 0.0f },
                .TexIndex = 0
            },
            // Bottom-Right
            TextVertex
            {
                .WorldPosition = { worldBottomRight.X, worldBottomRight.Y, worldBottomRight.Z },
                .Color = color,
                .TexCoord = { 1.0f, 0.0f },
                .TexIndex = 0
            },
            // Top-Right
            TextVertex
            {
                .WorldPosition = { worldTopRight.X, worldTopRight.Y, worldTopRight.Z },
                .Color = color,
                .TexCoord = { 1.0f, 1.0f },
                .TexIndex = 0
            },
            // Top-Left
            TextVertex
            {
                .WorldPosition = { worldTopLeft.X, worldTopLeft.Y, worldTopLeft.Z },
                .Color = color,
                .TexCoord = { 0.0f, 1.0f },
                .TexIndex = 0
            }
        };
    }
}
