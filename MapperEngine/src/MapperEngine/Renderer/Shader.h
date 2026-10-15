#pragma once

#include "MapperEngine/Core.h"
#include "mppch.h"

namespace Renderer {

	MAPPER_API uint32_t CreateComputeShader(const std::filesystem::path& path);
	MAPPER_API uint32_t ReloadComputeShader(uint32_t shaderHandle, const std::filesystem::path& path);

	MAPPER_API uint32_t CreateGraphicsShader(const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);
	MAPPER_API uint32_t ReloadGraphicsShader(uint32_t shaderHandle, const std::filesystem::path& vertexPath, const std::filesystem::path& fragmentPath);

}