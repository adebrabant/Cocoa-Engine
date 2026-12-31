#include "Graphics/Renderer2D.hpp"
#include "Graphics/ShaderManager.hpp"
#include "Graphics/TextureManager.hpp"
#include "Graphics/MaterialManager.hpp"
#include "Graphics/SpriteManager.hpp"
#include "Graphics/FontAtlasManager.hpp"
#include "Graphics/GraphicsDevice.hpp"

#include <algorithm>

namespace Cocoa::Graphics
{
	Renderer2D::Renderer2D(
		GraphicsDevice& graphicsDevice,
		ShaderManager& shaderManager,
		TextureManager& textureManager,
		MaterialManager& materialManager,
		SpriteManager& spriteManager,
		FontAtlasManager& fontAtlasManager
	) :
		m_drawSubmissions(),
		m_renderStatistics(),
		m_graphicsDevice(graphicsDevice),
		m_quadBatch(
			graphicsDevice,
			shaderManager,
			textureManager,
			materialManager,
			spriteManager,
			m_renderStatistics),
		m_circleBatch(
			graphicsDevice,
			materialManager,
			shaderManager,
			m_renderStatistics),
		m_lineBatch(
			graphicsDevice,
			materialManager,
			shaderManager,
			m_renderStatistics),
		m_textBatch(
			graphicsDevice,
			fontAtlasManager,
			materialManager,
			shaderManager,
			textureManager,
			m_renderStatistics),
		m_viewProjectionMatrix()
	{

	}

	Renderer2D::~Renderer2D() = default;

	void Renderer2D::BeginDraw(const Math::Matrix4f& viewProjectionMatrix)
	{
		m_renderStatistics.Reset();
		m_drawSubmissions.clear();
		m_viewProjectionMatrix = viewProjectionMatrix;
	}

	void Renderer2D::DrawQuad(
		const Math::Matrix4f& modelMatrix,
		const Math::Vector4f& color,
		const MaterialHandle materialHandle,
		const SortLayer sortingLayer,
		const int sortingOrder)
	{
		m_drawSubmissions.emplace_back(
			sortingLayer,
			sortingOrder,
			BatchType::Quad,
			ColorQuadDrawSubmission
			{
				modelMatrix,
				color,
				materialHandle
			}
		);
	}

	void Renderer2D::DrawQuad(
		const Math::Matrix4f& modelMatrix,
		const MaterialHandle materialHandle,
		const TextureHandle textureHandle,
		const Math::Vector2f& tilingFactor,
		const SortLayer sortingLayer,
		const int sortingOrder)
	{
		m_drawSubmissions.emplace_back(
			sortingLayer,
			sortingOrder,
			BatchType::Quad,
			QuadDrawSubmission {
				modelMatrix,
				materialHandle,
				textureHandle,
				tilingFactor }
		);
	}

	void Renderer2D::DrawQuad(
		const Math::Matrix4f& modelMatrix,
		const MaterialHandle materialHandle,
		const SpriteHandle spriteHandle,
		const Math::Vector2f& tilingFactor,
		const bool flipVertical,
		const bool flipHorizontal,
		const SortLayer sortingLayer,
		const int sortingOrder)
	{
		m_drawSubmissions.emplace_back(
			sortingLayer,
			sortingOrder,
			BatchType::Quad,
			SpriteDrawSubmission {
				modelMatrix,
				materialHandle,
				spriteHandle,
				tilingFactor,
				flipVertical,
				flipHorizontal }
		);
	}

	void Renderer2D::DrawCircle(
		const Math::Matrix4f& modelMatrix,
		const Math::Vector4f& color,
		const MaterialHandle materialHandle,
		const float thickness,
		const float fade,
		const SortLayer sortingLayer,
		const int sortingOrder)
	{
		m_drawSubmissions.emplace_back(
			sortingLayer,
			sortingOrder,
			BatchType::Circle,
			CircleDrawSubmission {
				modelMatrix,
				color,
				materialHandle,
				thickness,
				fade
			}
		);
	}

	void Renderer2D::DrawLine(
		const MaterialHandle materialHandle,
		const Math::Matrix4f& modelMatrix,
		const Math::Vector4f& color,
		const Math::Vector2f& startPoint,
		const Math::Vector2f& endPoint,
		const float thickness,
		const float fade,
		const SortLayer sortingLayer,
		const int sortingOrder)
	{
		m_drawSubmissions.emplace_back(
			sortingLayer,
			sortingOrder,
			BatchType::Line,
			LineDrawSubmission {
				materialHandle,
				modelMatrix,
				color,
				startPoint,
				endPoint,
				thickness,
				fade
			}
		);
	}

	void Renderer2D::DrawText(
		const FontHandle fontHandle,
		const MaterialHandle materialHandle,
		const std::string& text,
		const Math::Matrix4f& modelMatrix,
		const Math::Vector4f& color,
		const SortLayer sortingLayer,
		const int sortingOrder)
	{
		m_drawSubmissions.emplace_back(
			sortingLayer,
			sortingOrder,
			BatchType::Text,
			TextDrawSubmission {
				fontHandle,
				materialHandle,
				text,
				modelMatrix,
				color
			}
		);
	}

	void Renderer2D::EndDraw()
	{
		if (m_drawSubmissions.empty())
			return;

		struct SortedDrawSubmission
		{
			SortLayer SortingLayer;
			int SortingOrder;
			size_t Index;
		};

		std::vector<SortedDrawSubmission> sortedDrawSubmissions;
		sortedDrawSubmissions.reserve(m_drawSubmissions.size());

		for (auto i = 0; i < m_drawSubmissions.size(); ++i)
		{
			sortedDrawSubmissions.emplace_back(
				m_drawSubmissions[i].SortingLayer,
				m_drawSubmissions[i].SortingOrder,
				i
			);
		}

		std::stable_sort(sortedDrawSubmissions.begin(), sortedDrawSubmissions.end(),
			[](const SortedDrawSubmission& a, const SortedDrawSubmission& b)
			{
				if (a.SortingLayer != b.SortingLayer)
				{
					return a.SortingLayer < b.SortingLayer;
				}

				return a.SortingOrder < b.SortingOrder;
			});

		for (size_t i = 0; i < sortedDrawSubmissions.size(); ++i)
		{
			const auto& drawSubmission = m_drawSubmissions[sortedDrawSubmissions[i].Index];
			if (const auto* quadData = std::get_if<QuadDrawSubmission>(&drawSubmission.Data))
			{
				m_quadBatch.Draw(
					quadData->ModelMatrix,
					quadData->Material,
					quadData->Texture,
					quadData->TilingFactor
				);
			}
			else if (const auto* spriteData = std::get_if<SpriteDrawSubmission>(&drawSubmission.Data))
			{
				m_quadBatch.Draw(
					spriteData->ModelMatrix,
					spriteData->Material,
					spriteData->Sprite,
					spriteData->TilingFactor,
					spriteData->FlipVertical,
					spriteData->FlipHorizontal
				);
			}
			else if (const auto* colorQuadData = std::get_if<ColorQuadDrawSubmission>(&drawSubmission.Data))
			{
				m_quadBatch.Draw(
					colorQuadData->ModelMatrix,
					colorQuadData->Color,
					colorQuadData->Material
				);
			}
			else if (const auto* circleData = std::get_if<CircleDrawSubmission>(&drawSubmission.Data))
			{
				m_circleBatch.Draw(
					circleData->ModelMatrix,
					circleData->Material,
					circleData->Color,
					circleData->Thickness,
					circleData->Fade
				);
			}
			else if (const auto* lineData = std::get_if<LineDrawSubmission>(&drawSubmission.Data))
			{
				m_lineBatch.Draw(
					lineData->Material,
					lineData->ModelMatrix,
					lineData->Color,
					lineData->StartPoint,
					lineData->EndPoint,
					lineData->Thickness,
					lineData->Fade
				);
			}
			else if (const auto* textData = std::get_if<TextDrawSubmission>(&drawSubmission.Data))
			{
				m_textBatch.Draw(
					textData->Font,
					textData->Material,
					textData->Text,
					textData->ModelMatrix,
					textData->Color
				);
			}

			if (i == m_drawSubmissions.size() - 1 ||
				drawSubmission.Batch != m_drawSubmissions[sortedDrawSubmissions[i+1].Index].Batch)
			{
				switch (drawSubmission.Batch)
				{
				case BatchType::Quad:
					m_quadBatch.Flush(m_viewProjectionMatrix);
					break;
				case BatchType::Circle:
					m_circleBatch.Flush(m_viewProjectionMatrix);
					break;
				case BatchType::Line:
					m_lineBatch.Flush(m_viewProjectionMatrix);
					break;
				case BatchType::Text:
					m_textBatch.Flush(m_viewProjectionMatrix);
					break;
				}
			}
		}
	}

	const Viewport& Renderer2D::GetViewport() const
	{
		return m_graphicsDevice.GetViewport();
	}
}
