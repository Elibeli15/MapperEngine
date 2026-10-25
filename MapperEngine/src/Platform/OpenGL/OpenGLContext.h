#pragma once

#include "MapperEngine/Renderer/GraphicsContext.h"

struct GLFWwindow;

namespace MapperEngine
{
    class OpenGLContext : public GraphicsContext
    {
    public:
        OpenGLContext(GLFWwindow* windowHandle);

        virtual void Init() override;
        virtual void SwapBuffers() override;
    private:
        GLFWwindow* m_WindowHandle;
    };
}