#include "mppch.h"

#include "WindowsWindow.h"

#include <stdexcept>

namespace MapperEngine {

    static bool s_GLFWInitialized = false;

    static void GLFWErrorCallback(int error, const char* decription)
    {
        MAPPER_CORE_ERROR("GLFW Error ({0}): {1}", error, decription);
    }

    Window* Window::Create(const WindowSpecification& props)
    {
        return new WindowsWindow(props);
    }

    void WindowsWindow::Destroy()
    {
        Shutdown();
    }

    WindowsWindow::WindowsWindow(const WindowSpecification& props)
    {
        Init(props);
    }

    WindowsWindow::~WindowsWindow()
    {
        Shutdown();
    }

    void WindowsWindow::Init(const WindowSpecification& props)
    {
        m_Data.Title = props.Title;
        m_Data.Width = props.Width;
        m_Data.Height = props.Height;
        m_Data.VSync = props.VSync;

        MAPPER_CORE_INFO("Creating Window {0} ({1}, {2})", props.Title, props.Width, props.Height);
        
        if (!s_GLFWInitialized)
        {
            MAPPER_CORE_INFO("Trying to Initialize GLFW");
            //TODO: glfwTerminate on system shutdown
            int success = glfwInit();
            MAPPER_CORE_ASSERT(success, "Could not initialize GLFW!");
            if (!success)
                throw std::runtime_error("Could not initialize GLFW");
            glfwSetErrorCallback(GLFWErrorCallback);
            s_GLFWInitialized = true;
            MAPPER_CORE_INFO("Initialized GLFW");
        }
        
        glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
        glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 5);
		glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
		glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GL_TRUE);
        
        MAPPER_CORE_INFO("Initializing GLFW window");
        m_Window = glfwCreateWindow((int)props.Width, (int)props.Height, m_Data.Title.c_str(), nullptr, nullptr);
        if (!m_Window)
		{
            MAPPER_CORE_ERROR("Failed to create GLFW window!\n");
			assert(false);
            throw std::runtime_error("Failed to create GLFW window");
		}
        MAPPER_CORE_INFO("Initialized GLFW window");

        glfwMakeContextCurrent(m_Window);
        
        if (!gladLoadGLLoader(reinterpret_cast<GLADloadproc>(glfwGetProcAddress)))
        {
            MAPPER_CORE_ERROR("Failed to load OpenGL functions!");
            assert(false);
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
            throw std::runtime_error("Failed to load OpenGL functions; check that the context is current");
        }
        if (!GLAD_GL_VERSION_4_5)
        {
            glfwDestroyWindow(m_Window);
            m_Window = nullptr;
            throw std::runtime_error("This renderer requires OpenGL 4.5 or newer");
        }

        glfwSetWindowUserPointer(m_Window, &m_Data);
        SetVSync(m_Data.VSync);

        // Set GLFW callbacks
        glfwSetWindowSizeCallback(m_Window, [](GLFWwindow* window, int width, int height)
        {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
            data.Width = width;
            data.Height = height;

            WindowResizeEvent event(width, height);
            data.EventCallback(event);
        });

        glfwSetWindowCloseCallback(m_Window, [](GLFWwindow* window)
        {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);

            WindowCloseEvent event;
            data.EventCallback(event);
        });

        glfwSetKeyCallback(m_Window, [](GLFWwindow* window, int key, int scancode, int action, int mods)
        {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
            
            switch (action)
            {
                case GLFW_PRESS:
                {
                    KeyPressedEvent event(key, 0);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE:
                {
                    KeyReleasedEvent event(key);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_REPEAT:
                {
                    KeyPressedEvent event(key, 1);
                    data.EventCallback(event);
                    break;
                }
            }
        });

        glfwSetCharCallback(m_Window, [](GLFWwindow* window, unsigned int keycode)
        {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
            
            KeyTypedEvent event(keycode);
            data.EventCallback(event);
        });

        glfwSetMouseButtonCallback(m_Window, [](GLFWwindow* window, int button, int action, int mods)
        {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
            
            switch (action)
            {
                case GLFW_PRESS:
                {
                    MouseButtonPressedEvent event(button);
                    data.EventCallback(event);
                    break;
                }
                case GLFW_RELEASE:
                {
                    MouseButtonReleasedEvent event(button);
                    data.EventCallback(event);
                    break;
                }
            }
        });

        glfwSetScrollCallback(m_Window, [](GLFWwindow* window, double xOffset, double yOffset)
        {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
            
            MouseScrolledEvent event((float)xOffset, (float)yOffset);
            data.EventCallback(event);
        });

        glfwSetCursorPosCallback(m_Window, [](GLFWwindow* window, double xPos, double yPos)
        {
            WindowData& data = *(WindowData*)glfwGetWindowUserPointer(window);
            
            MouseMovedEvent event((float)xPos, (float)yPos);
            data.EventCallback(event);
        }); 

    }

    glm::vec2 WindowsWindow::GetFramebufferSize() const
	{
		int width, height;
		glfwGetFramebufferSize(m_Window, &width, &height);
		return { width, height };
	}

	glm::vec2 WindowsWindow::GetMousePos() const
	{
		double x, y;
		glfwGetCursorPos(m_Window, &x, &y);
		return { static_cast<float>(x), static_cast<float>(y) };
	}

    bool WindowsWindow::ShouldClose() const
	{
		return glfwWindowShouldClose(m_Window) != 0;
	}

    void WindowsWindow::Shutdown()
    {
        if (m_Window)
			glfwDestroyWindow(m_Window);

		m_Window = nullptr;
    }

    void WindowsWindow::OnUpdate()
    {
        glfwSwapBuffers(m_Window);
    }

    void WindowsWindow::SetVSync(bool enabled)
    {
        if (enabled)
            glfwSwapInterval(1);
        else
            glfwSwapInterval(0);

        m_Data.VSync = enabled;
    }

    bool WindowsWindow::IsVSync() const
    {
        return m_Data.VSync;
    }

}