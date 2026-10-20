#pragma once

#include "MapperEngine/Layer.h"

#include "MapperEngine/Events/InputEvents.h"
#include "MapperEngine/Events/WindowEvents.h"

namespace MapperEngine
{
    class MAPPER_API ImGuiLayer : public Layer
    {
    public:
        ImGuiLayer();
        ~ImGuiLayer() = default;

        void OnAttach() override;
        void OnDetach() override;
        void OnUpdate(float dt) override;
        void OnEvent(Event& event) override;
    private:
        float m_Time = 0.0f;
    };
}