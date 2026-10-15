#ifdef OLD
#pragma once

#include "mppch.h"

#include "Core.h"
#include "Event.h"

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

namespace MapperEngine
{
    struct WindowSpecification
    {
        std::string Title;
        uint32_t Width = 1280;
        uint32_t Height = 720;
        bool IsResizable = true;
        bool VSync = true;

        using EventCallbackFn = std::function<void(Event&)>;
        EventCallbackFn EventCallback;
    };

    class MAPPER_API Window
    {
    public:
        Window(const WindowSpecification& specification = WindowSpecification());
        ~Window();

        void Create();
        void Destroy();

        void Update();

        void RaiseEvent(Event& event);

        glm::vec2 GetFramebufferSize() const;
        glm::vec2 GetMousePos() const;

        bool ShouldClose() const;

        GLFWwindow* GetHandle() const { return m_Handle; }
    private:
        WindowSpecification m_Specification;

        GLFWwindow* m_Handle = nullptr;
    };
}
#endif