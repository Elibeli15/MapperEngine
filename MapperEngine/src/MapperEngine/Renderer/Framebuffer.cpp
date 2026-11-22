#include "mppch.h"
#include "MapperEngine/Renderer/Framebuffer.h"

#include "MapperEngine/Renderer/Renderer.h"
#include "Platform/OpenGL/OpenGLFramebuffer.h"

namespace MapperEngine
{

    Ref<Framebuffer> Framebuffer::Create(const FramegbufferSpecification& spec)
    {
        switch (Renderer::GetAPI())
        {
        case RendererAPI::API::None:     MAPPER_CORE_ASSERT(false, "RendererAPI::NONE is currently not supported!"); return nullptr;
        case RendererAPI::API::OpenGL:   return CreateRef<OpenGLFramebuffer>(spec);
        }

        MAPPER_CORE_ASSERT(false, "Unknown RendererAPI!");
        return nullptr;
    }

}