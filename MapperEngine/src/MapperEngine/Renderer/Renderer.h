#pragma once

#include "MapperEngine/Core.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

#include <filesystem>

namespace Renderer
{

	struct Texture
	{
		GLuint Handle = 0;
		uint32_t Width = 0;
		uint32_t Height = 0;
	};

	struct Framebuffer
	{
		GLuint Handle = 0;
		Texture ColorAttachment;
	};

	MAPPER_API Texture CreateTexture(int width, int height);
	MAPPER_API Texture LoadTexture(const std::filesystem::path& path);
	MAPPER_API Framebuffer CreateFramebufferWithTexture(const Texture texture);
	MAPPER_API bool AttachTextureToFramebuffer(Framebuffer& framebuffer, const Texture texture);
	MAPPER_API void BlitFramebufferToSwapchain(const Framebuffer framebuffer);
}