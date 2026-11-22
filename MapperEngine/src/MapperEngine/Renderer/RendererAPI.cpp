#include "mppch.h"
#include "MapperEngine/Renderer/RendererAPI.h"
#include "Platform/OpenGL/OpenGLRendererAPI.h"

namespace MapperEngine
{
    RendererAPI::API RendererAPI::s_API = RendererAPI::API::OpenGL;

    Scope<RendererAPI> RendererAPI::Create()
    {
        switch (s_API)
        {
            case RendererAPI::API::None:     MAPPER_CORE_ASSERT(false, "RendererAPI::NONE is currently not supported!"); return nullptr;
            case RendererAPI::API::OpenGL:   return CreateScope<OpenGLRendererAPI>();
        }

        MAPPER_CORE_ASSERT(false, "Unknown RendererAPI!");
        return nullptr;
    }
}