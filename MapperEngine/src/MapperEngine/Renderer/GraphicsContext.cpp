#include "mppch.h"
#include "MapperEngine/Renderer/GraphicsContext.h"

#include "MapperEngine/Renderer/Renderer.h"
#include "Platform/OpenGL/OpenGLContext.h"

namespace MapperEngine
{
    Scope<GraphicsContext> GraphicsContext::Create(void* window)
    {
        switch (Renderer::GetAPI())
        {
            case RendererAPI::API::None:     MAPPER_CORE_ASSERT(false, "RendererAPI::NONE is currently not supported!"); return nullptr;
            case RendererAPI::API::OpenGL:   return CreateScope<OpenGLContext>(static_cast<GLFWwindow*>(window));
        }

        MAPPER_CORE_ASSERT(false, "Unknown RendererAPI!");
        return nullptr;
    }
}