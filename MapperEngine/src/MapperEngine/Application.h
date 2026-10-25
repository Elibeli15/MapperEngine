#pragma once

#include "mppch.h"
#include "Core.h"
#include "LayerStack.h"
#include "Window.h"
#include "Events/Event.h"
#include "Events/WindowEvents.h"

#include "ImGui/ImGuiLayer.h"

#include "Renderer/Shader.h"
#include "Renderer/Buffer.h"
#include "Renderer/VertexArray.h"

#include "Renderer/OrthographicCamera.h"

int main(int argc, char** argv);

namespace MapperEngine
{
    struct ApplicationCommandLineArgs
	{
		int Count = 0;
		char** Args = nullptr;

		const char* operator[](int index) const
		{
            MAPPER_CORE_ASSERT(index >= 0 && index < Count, "Index out of range");
			return Args[index];
		}
	};

    struct ApplicationSpecification
    {
        std::string Name = "Application";
        std::string WorkingDirectory;
        ApplicationCommandLineArgs CommandLineArgs;
    };

    struct TransitionQueue_t
    {
        Layer* activeLayer;
        std::unique_ptr<Layer> toLayer;
    };
    

    class Application
    {
    public:
        Application(const ApplicationSpecification& specification = ApplicationSpecification());
        virtual ~Application();

        void Stop();
        
        void OnEvent(Event& e);
        
        void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);

        Window& GetWindow() { return *m_Window; }
        
        static Application& Get() { return *s_Application; }
        
		const ApplicationSpecification& GetSpecification() const { return m_Specification; }
        
        static float GetTime();

        //void SubmitToMainThread(const std::function<void()>& function);
        
        void AddToTransitionQueue(TransitionQueue_t transition)
        {
            m_TransitionQueue.push_back(std::move(transition));
        }
        
        void QueueEvent(Event& e)
        {
            m_EventStack.emplace_back(e.Clone());
        }
        
        template<typename TLayer>
        requires(std::is_base_of_v<Layer, TLayer>)
        TLayer* GetLayer()
        {
            for (const auto& layer : m_LayerStack)
            {
                if (auto casted = dynamic_cast<TLayer*>(layer))
                {
                    return casted;
                }
            }
            return nullptr;
        }
        
    private:
        void Run();
        void RaiseEvent(Event& event);

        bool OnWindowClose(WindowCloseEvent& e);
        bool OnWindowResize(WindowResizeEvent& e);
        
        //void ExecuteMainThread();
        
        void TransitionLayers(std::function<void(Layer* activeLayer, std::unique_ptr<Layer> toLayer)> func);
        void DispatchEvents();
    private:
        ApplicationSpecification m_Specification;
        std::unique_ptr<Window> m_Window;
        ImGuiLayer* m_ImGuiLayer;
        bool m_Running = true;
        bool m_Minimized = false;
        LayerStack m_LayerStack;
        float m_LastFrameTime = 0.0f;

        std::vector<std::function<void()>> m_MainThreadQueue;
		std::mutex m_MainThreadQueueMutex;

        std::vector<std::unique_ptr<Event>> m_EventStack;
        std::vector<TransitionQueue_t> m_TransitionQueue;

        friend class Layer;
    private:
        static Application* s_Application;
        friend int ::main(int argc, char** argv);

        //Temp:
        std::shared_ptr<Shader> m_Shader;
        std::shared_ptr<VertexArray> m_VertexArray;
        std::shared_ptr<VertexBuffer> m_VertexBuffer;
        std::shared_ptr<IndexBuffer> m_IndexBuffer;

        OrthographicCamera m_Camera;
    };

    Application* CreateApplication(ApplicationCommandLineArgs args = ApplicationCommandLineArgs());
}