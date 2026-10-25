#pragma once

#include "MapperEngine/Window.h"
#include "MapperEngine/Events/Event.h"
#include "MapperEngine/Events/WindowEvents.h"
#include "MapperEngine/Events/InputEvents.h"
#include "MapperEngine/Renderer/GraphicsContext.h"

#include <GLFW/glfw3.h>

namespace MapperEngine {

    class WindowsWindow : public Window
    {
    public:
        WindowsWindow(const WindowSpecification& props);
        virtual ~WindowsWindow();

        void OnUpdate() override;
        void Destroy() override;

        bool ShouldClose() const override;

        inline unsigned int GetWidth() const override { return m_Data.Width; }
        inline unsigned int GetHeight() const override { return m_Data.Height; }

        glm::vec2 GetFramebufferSize() const override;
        glm::vec2 GetMousePos() const override;

        virtual void* GetNativeWindow() const override { return m_Window; }

        // Window attributes
        inline void SetEventCallback(const EventCallbackFn& callback) override { m_Data.EventCallback = callback; }
        void SetVSync(bool enabled) override;
        bool IsVSync() const override;
    private:
        virtual void Init(const WindowSpecification& props);
        virtual void Shutdown();
    private:
        GLFWwindow* m_Window;
        GraphicsContext* m_Context;

        struct WindowData
        {
            std::string Title;
            unsigned int Width, Height;
            bool VSync;

            EventCallbackFn EventCallback;
        };
        
        WindowData m_Data;

    };

}