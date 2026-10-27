#include "mppch.h"
#include "Buffer.h"

#include "Renderer.h"

#include "Platform/OpenGL/OpenGLBuffer.h"

namespace MapperEngine
{
    Ref<VertexBuffer> VertexBuffer::Create(float* vertices, uint32_t size)
    {
        switch (Renderer::GetAPI())
        {
        case RendererAPI::API::None:     MAPPER_CORE_ASSERT(false, "RendererAPI::NONE is currently not supperted!"); return nullptr;
        case RendererAPI::API::OpenGL:   return std::make_shared<OpenGLVertexBuffer>(vertices, size);
        }

        MAPPER_CORE_ASSERT(false, "Unknown RendererAPI!");
        return nullptr;
    }

    Ref<IndexBuffer> IndexBuffer::Create(uint32_t* indices, uint32_t count)
    {
        switch (Renderer::GetAPI())
        {
        case RendererAPI::API::None:     MAPPER_CORE_ASSERT(false, "RendererAPI::NONE is currently not supperted!"); return nullptr;
        case RendererAPI::API::OpenGL:   return std::make_shared<OpenGLIndexBuffer>(indices, count);
        }

        MAPPER_CORE_ASSERT(false, "Unknown RendererAPI!");
        return nullptr;
    }

}