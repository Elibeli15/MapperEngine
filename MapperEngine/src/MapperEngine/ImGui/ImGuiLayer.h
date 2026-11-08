#pragma once

#include "MapperEngine/Core/Layer.h"

#include "MapperEngine/Events/InputEvents.h"
#include "MapperEngine/Events/WindowEvents.h"

namespace MapperEngine
{
    class ImGuiLayer : public Layer
    {
    public:
        ImGuiLayer();
        ~ImGuiLayer() = default;

        virtual void OnAttach() override;
        virtual void OnDetach() override;
        //virtual void OnEvent(Event& e) override;

        void Begin();
        void End();
    private:
        float m_Time = 0.0f;
    };
}