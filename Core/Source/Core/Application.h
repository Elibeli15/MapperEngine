#pragma once

#include "Layer.h"
#include "Window.h"
#include "Event.h"

#include <glm/glm.hpp>

#include <string>
#include <memory>
#include <vector>
#include <set>
#include <functional>
#include <type_traits>

namespace Core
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
    

    class Application
    {
    public:
        Application(const ApplicationSpecification& specification = ApplicationSpecification());
        ~Application();

        void Run();
        void Stop();

        void RaiseEvent(Event& event);

        template<typename TLayer>
        requires(std::is_base_of_v<Layer, TLayer>)
        void PushLayer()
        {
            m_LayerStack.push_back(std::make_unique<TLayer>());
        }

        void AddToTransitionQueue(TransitionQueue_t transition)
        {
            m_TransitionQueue.push_back(std::move(transition));
        }

        template<typename TLayer>
        requires(std::is_base_of_v<Layer, TLayer>)
        TLayer* GetLayer()
        {
            for (const auto& layer : m_LayerStack)
            {
                if (auto casted = dynamic_cast<TLayer*>(layer.get()))
                {
                    return casted;
                }
            }
            return nullptr;
        }

        glm::vec2 GetFramebufferSize() const;

        std::shared_ptr<Window> GetWindow() const { return m_Window; }

        static Application& Get();
        static float GetTime();

        void TransitionLayers(std::function<void(Layer* activeLayer, std::unique_ptr<Layer> toLayer)> func);
    private:
        ApplicationSpecification m_Specification;
        std::shared_ptr<Window> m_Window;
        bool m_Running = false;

        std::vector<std::unique_ptr<Layer>> m_LayerStack;

        //Var for LayerTransition, maybe sum like Datatype {curren Layer; transition to layer} and push it on an queue
        std::vector<TransitionQueue_t> m_TransitionQueue;

        friend class Layer;
    };
}