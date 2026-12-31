#pragma once

#include "Math/Vector2f.hpp"
#include "Math/Vector4f.hpp"
#include "Math/Matrix4f.hpp"
#include "Graphics/QuadBatch.hpp"
#include "Graphics/CircleBatch.hpp"
#include "Graphics/LineBatch.hpp"
#include "Graphics/TextBatch.hpp"
#include "Graphics/SortLayer.hpp"
#include "Graphics/GraphicsHandles.hpp"
#include "Graphics/RenderStatistics.hpp"
#include "Graphics/Viewport.hpp"

#include <string>
#include <variant>

namespace Cocoa::Graphics
{
	class GraphicsDevice;
	class ShaderManager;
	class TextureManager;
	class MaterialManager;
	class SpriteManager;
	class FontAtlasManager;

	class Renderer2D
	{
	public:
		Renderer2D(
			GraphicsDevice& graphicsDevice, 
			ShaderManager& shaderManager, 
			TextureManager& textureManager, 
			MaterialManager& materialManager,
			SpriteManager& spriteManager,
			FontAtlasManager& fontAtlasManager
		);
		~Renderer2D();

		void BeginDraw(const Math::Matrix4f& viewProjectionMatrix);
		void DrawQuad(
			const Math::Matrix4f& modelMatrix,
			const Math::Vector4f& color,
			MaterialHandle materialHandle,
			SortLayer sortingLayer,
			int sortingOrder
		);
		void DrawQuad(
			const Math::Matrix4f& modelMatrix,
			MaterialHandle materialHandle,
			TextureHandle textureHandle,
			const Math::Vector2f& tilingFactor,
			SortLayer sortingLayer,
			int sortingOrder
		);
		void DrawQuad(
			const Math::Matrix4f& modelMatrix,
			MaterialHandle materialHandle,
			SpriteHandle spriteHandle,
			const Math::Vector2f& tilingFactor,
			bool flipVertical,
			bool flipHorizontal,
			SortLayer sortingLayer,
			int sortingOrder
		);
		void DrawCircle(
			const Math::Matrix4f& modelMatrix,
			const Math::Vector4f& color,
			MaterialHandle materialHandle,
			float thickness,
			float fade,
			SortLayer sortingLayer,
			int sortingOrder
		);
		void DrawLine(
			MaterialHandle materialHandle,
			const Math::Matrix4f& modelMatrix,
			const Math::Vector4f& color,
			const Math::Vector2f& startPoint,
			const Math::Vector2f& endPoint,
			float thickness,
			float fade,
			SortLayer sortingLayer,
			int sortingOrder
		);
		void DrawText(
			FontHandle fontHandle,
			MaterialHandle materialHandle,
			const std::string& text,
			const Math::Matrix4f& modelMatrix,
			const Math::Vector4f& color,
			SortLayer sortingLayer,
			int sortingOrder
		);
		void EndDraw();

		[[nodiscard]] const RenderStatistics& GetRenderStatistics() const { return m_renderStatistics; }
		[[nodiscard]] const Viewport& GetViewport() const;

	private:
		enum class BatchType
		{
			Quad,
			Circle,
			Line,
			Text
		};
		struct QuadDrawSubmission
		{
			Math::Matrix4f ModelMatrix{};
			MaterialHandle Material{};
			TextureHandle Texture{};
			Math::Vector2f TilingFactor{};
		};
		struct SpriteDrawSubmission
		{
			Math::Matrix4f ModelMatrix{};
			MaterialHandle Material{};
			SpriteHandle Sprite{};
			Math::Vector2f TilingFactor{};
			bool FlipVertical{};
			bool FlipHorizontal{};
		};
		struct ColorQuadDrawSubmission
		{
			Math::Matrix4f ModelMatrix{};
			Math::Vector4f Color{};
			MaterialHandle Material{};
		};
		struct CircleDrawSubmission
		{
			Math::Matrix4f ModelMatrix{};
			Math::Vector4f Color{};
			MaterialHandle Material{};
			float Thickness{};
			float Fade{};
		};
		struct LineDrawSubmission
		{
			MaterialHandle Material{};
			Math::Matrix4f ModelMatrix{};
			Math::Vector4f Color{};
			Math::Vector2f StartPoint{};
			Math::Vector2f EndPoint{};
			float Thickness{};
			float Fade{};
		};
		struct TextDrawSubmission
		{
			FontHandle Font{};
			MaterialHandle Material{};
			std::string Text{};
			Math::Matrix4f ModelMatrix{};
			Math::Vector4f Color{};
		};
		struct DrawSubmission
		{
			SortLayer SortingLayer{};
			int SortingOrder{};
			BatchType Batch{};
			std::variant<
				QuadDrawSubmission,
				SpriteDrawSubmission,
				ColorQuadDrawSubmission,
				CircleDrawSubmission,
				LineDrawSubmission,
				TextDrawSubmission> Data;
		};
	
	private:
		std::vector<DrawSubmission> m_drawSubmissions;
		RenderStatistics m_renderStatistics;
		GraphicsDevice& m_graphicsDevice;
		QuadBatch m_quadBatch;
		CircleBatch m_circleBatch;
		LineBatch m_lineBatch;
		TextBatch m_textBatch;
		Math::Matrix4f m_viewProjectionMatrix;
	};
}
