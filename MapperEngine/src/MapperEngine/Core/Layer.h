#pragma once

#include "mppch.h"
#include "MapperEngine/Core/Timestep.h"
#include "MapperEngine/Events/Event.h"

namespace MapperEngine
{
    class Layer
    {
    public:
        Layer(const std::string& name = "Layer");
        virtual ~Layer() = default;

        virtual void OnAttach() {}
        virtual void OnDetach() {}

        virtual void OnEvent(Event& event) {}

        virtual void OnUpdate(Timestep ts) {}
        virtual void OnImGuiRender() {}

        template<std::derived_from<Layer> T, typename... Args>
        void TransitionTo(Args&&... args)
        {
            // 1. Create a unique pointer(ptr) for T which is a class derived from Layer and give it args as argument
            // 2. In the Stack move the newly created ptr in the place of the pointer which is calling this Method
            // 3. Execute the QueueTransition Method with the newly created Layer ptr as argument
            QueueTransition(std::move(std::make_unique<T>(std::forward<Args>(args)...)));
        }
        
        inline const std::string& GetName() const { return m_DebugName; }
    protected:
        std::string m_DebugName;
    private:
        void QueueTransition(std::unique_ptr<Layer> layer);
    };

}