#include "mppch.h"
#include "Texture.h"

#include "Renderer.h"
#include "Platform/OpenGL/OpenGLTexture.h"

namespace MapperEngine
{
    Ref<Texture2D> Texture2D::Create(const std::string& path)
    {
        switch (Renderer::GetAPI())
        {
        case RendererAPI::API::None:     MAPPER_CORE_ASSERT(false, "RendererAPI::NONE is currently not supperted!"); return nullptr;
        case RendererAPI::API::OpenGL:   return std::make_shared<OpenGLTexture2D>(path);
        }

        MAPPER_CORE_ASSERT(false, "Unknown RendererAPI!");
        return nullptr;
    }
}