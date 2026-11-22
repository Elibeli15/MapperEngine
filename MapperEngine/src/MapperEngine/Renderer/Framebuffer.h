#pragma once
#include "MapperEngine/Core/Core.h"

namespace MapperEngine
{
    struct FramegbufferSpecification
    {
        uint32_t Width, Height;
        //Format
        uint32_t Samples = 1;

        bool SwapChainTarget = false;
    };

    class Framebuffer
    {
    public:
        virtual ~Framebuffer() = default;

        virtual void Bind() = 0;
        virtual void Unbind() = 0;

        virtual void Resize(uint32_t width, uint32_t height) = 0;

        virtual uint32_t GetColorAttachmentRendererID() const = 0;

        virtual const FramegbufferSpecification& GetSpecification() const = 0;

        static Ref<Framebuffer> Create(const FramegbufferSpecification& spec);
    };
}