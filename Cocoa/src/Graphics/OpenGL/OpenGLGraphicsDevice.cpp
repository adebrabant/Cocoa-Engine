#include "Graphics/OpenGL/OpenGLGraphicsDevice.hpp"
#include "Graphics/OpenGL/OpenGLShader.hpp"
#include "Graphics/OpenGL/OpenGLVertexBuffer.hpp"
#include "Graphics/OpenGL/OpenGLVertexArray.hpp"
#include "Graphics/OpenGL/OpenGLIndexBuffer.hpp"
#include "Graphics/OpenGL/OpenGLTexture2D.hpp"
#include "Graphics/OpenGL/OpenGLFramebuffer.hpp"
#include "Graphics/TextureSpec.hpp"
#include "Graphics/BufferElement.hpp"
#include "Graphics/BufferLayout.hpp"

#include <GL/glew.h>

namespace Cocoa::Graphics
{
	OpenGLGraphicsDevice::OpenGLGraphicsDevice() :
		m_viewport(0, 0, 10, 10)
	{
		// Configure OpenGL to expect tightly packed pixel
		// rows without alignment padding
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	}

	OpenGLGraphicsDevice::~OpenGLGraphicsDevice() = default;

	void OpenGLGraphicsDevice::BeginFrame()
	{
		// ToDo: Reserved for per-frame graphics device setup
	}

	void OpenGLGraphicsDevice::EndFrame()
	{
		// ToDo: Reserved for per-frame graphics device cleanup/submission
	}

	void OpenGLGraphicsDevice::SetBlendMode(const BlendMode mode)
	{
		switch (mode)
		{
		case BlendMode::Opaque:
			glDisable(GL_BLEND);
			break;
		case BlendMode::Alpha:
			glEnable(GL_BLEND);
			glBlendEquation(GL_FUNC_ADD);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
			break;
		case BlendMode::Additive:
			glEnable(GL_BLEND);
			glBlendEquation(GL_FUNC_ADD);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE);
			break;
		case BlendMode::Subtractive:
			glEnable(GL_BLEND);
			glBlendEquation(GL_FUNC_SUBTRACT);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE);
			break;
		case BlendMode::ReverseSubtract:
			glEnable(GL_BLEND);
			glBlendEquation(GL_FUNC_REVERSE_SUBTRACT);
			glBlendFunc(GL_SRC_ALPHA, GL_ONE);
			break;
		}
	}

	void OpenGLGraphicsDevice::SetViewport(
		const int32_t x,
		const int32_t y,
		const uint32_t width,
		const uint32_t height)
	{
		glViewport(
			x,
			y,
			static_cast<GLsizei>(width),
			static_cast<GLsizei>(height)
		);

		m_viewport.Resize(x, y, width, height);
	}

	void OpenGLGraphicsDevice::SetClearColor(const float red, const float green, const float blue, const float alpha)
	{
		glClearColor(
			red,
			green,
			blue,
			alpha
		);
	}

	void OpenGLGraphicsDevice::Clear()
	{
		glClear(GL_COLOR_BUFFER_BIT);
	}

	Unique<Shader> OpenGLGraphicsDevice::CreateShader(const std::string& vertexSource, const std::string& fragmentSource)
	{
		return CreateUnique<OpenGLShader>(vertexSource, fragmentSource);
	}

	Unique<VertexArray> OpenGLGraphicsDevice::CreateVertexArray()
	{
		return CreateUnique<OpenGLVertexArray>();
	}

	Unique<VertexBuffer> OpenGLGraphicsDevice::CreateVertexBuffer(uint32_t size, const BufferLayout& bufferLayout)
	{
		return CreateUnique<OpenGLVertexBuffer>(size, bufferLayout);
	}

	Unique<VertexBuffer> OpenGLGraphicsDevice::CreateVertexBuffer(const void* vertices, uint32_t size, const BufferLayout& bufferLayout)
	{
		return CreateUnique<OpenGLVertexBuffer>(vertices, size, bufferLayout);
	}

	Unique<IndexBuffer> OpenGLGraphicsDevice::CreateIndexBuffer(const uint32_t* indices, uint32_t count)
	{
		return CreateUnique<OpenGLIndexBuffer>(indices, count);
	}

	Unique<Texture2D> OpenGLGraphicsDevice::CreateTexture2D(TextureSpec textureSpec, const unsigned char* pixels)
	{
		return CreateUnique<OpenGLTexture2D>(textureSpec, pixels);
	}

	Unique<Framebuffer> OpenGLGraphicsDevice::CreateFramebuffer(const FramebufferSpec& framebufferSpec)
	{
		return CreateUnique<OpenGLFramebuffer>(framebufferSpec);
	}

	void OpenGLGraphicsDevice::DrawIndexed(const VertexArray& vertexArray, uint32_t indexCount)
	{
		vertexArray.Bind();

		glDrawElements(
			GL_TRIANGLES,
			static_cast<GLsizei>(indexCount),
			GL_UNSIGNED_INT,
			nullptr
		);

		vertexArray.Unbind();
	}
}