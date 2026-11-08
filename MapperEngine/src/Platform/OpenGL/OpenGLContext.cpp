#include "mppch.h"
#include "Platform/OpenGL/OpenGLContext.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace MapperEngine
{
    OpenGLContext::OpenGLContext(GLFWwindow* windowHandle)
        : m_WindowHandle(windowHandle)
    {
        MAPPER_CORE_ASSERT(m_WindowHandle, "Window Handle is null!");
    }

    void OpenGLContext::Init()
    {
        MAPPER_PROFILE_FUNCTION();
        
        glfwMakeContextCurrent(m_WindowHandle);
        int status = gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress));
        MAPPER_CORE_ASSERT(status, "Failed to initialize GLAD!");
    }

    void OpenGLContext::SwapBuffers()
    {
        MAPPER_PROFILE_FUNCTION();

        glfwSwapBuffers(m_WindowHandle);
    }

}