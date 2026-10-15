#pragma once

#include "mppch.h"
#include "Core.h"
#include "LayerStack.h"
#include "Window.h"
#include "Events/Event.h"

#include <glm/glm.hpp>

namespace MapperEngine
{
    struct ApplicationSpecification
    {
        std::string Name = "Application";
        WindowSpecification WindowSpec;
    };

    struct TransitionQueue_t
    {
        Layer* activeLayer;
        std::unique_ptr<Layer> toLayer;
    };
    

    class MAPPER_API Application
    {
    public:
        Application(const ApplicationSpecification& specification = ApplicationSpecification());
        virtual ~Application();

        void Run();
        void Stop();

        void RaiseEvent(Event& event);

        /* Old Implementation (without LayerStack class)
        template<typename TLayer>
        requires(std::is_base_of_v<Layer, TLayer>)
        void PushLayer()
        {
            m_LayerStack.push_back(std::make_unique<TLayer>());
        }*/

        void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);

        void AddToTransitionQueue(TransitionQueue_t transition)
        {
            m_TransitionQueue.push_back(std::move(transition));
        }

        void QueueEvent(Event& event)
        {
            m_EventStack.emplace_back(event.Clone());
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

        glm::vec2 GetFramebufferSize() const;

        //std::unique_ptr<Window> GetWindow() const { return m_Window; }
        glm::vec2 GetMousePos() const { return m_Window->GetMousePos(); }

        static Application& Get();
        static float GetTime();

        void DispatchEvents();
        void TransitionLayers(std::function<void(Layer* activeLayer, std::unique_ptr<Layer> toLayer)> func);
    private:
        ApplicationSpecification m_Specification;
        std::unique_ptr<Window> m_Window;
        bool m_Running = false;

        //std::vector<std::unique_ptr<Layer>> m_LayerStack;
        LayerStack m_LayerStack;

        std::vector<std::unique_ptr<Event>> m_EventStack;

        //Var for LayerTransition, maybe sum like Datatype {curren Layer; transition to layer} and push it on an queue
        std::vector<TransitionQueue_t> m_TransitionQueue;

        friend class Layer;
    };

    Application* CreateApplication();
}