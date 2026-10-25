#include "mppch.h"
#include "VertexArray.h"

#include "Renderer.h"

#include "Platform/OpenGL/OpenGLVertexArray.h"

namespace MapperEngine
{
    VertexArray* VertexArray::Create()
    {
        switch (Renderer::GetAPI())
        {
        case RendererAPI::API::None:     MAPPER_CORE_ASSERT(false, "RendererAPI::NONE is currently not supperted!"); return nullptr;
        case RendererAPI::API::OpenGL:   return new OpenGLVertexArray();
        }

        MAPPER_CORE_ASSERT(false, "Unknown RendererAPI!");
        return nullptr;
    }
}