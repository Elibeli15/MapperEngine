#pragma once

#include "MapperEngine/Core/Layer.h"

#include "MapperEngine/Events/InputEvents.h"
#include "MapperEngine/Events/WindowEvents.h"

namespace MapperEngine
{
    enum EditorThemes
    {
        DarkTheme = 0, LightTheme = 1
    };

    class ImGuiLayer : public Layer
    {
    public:
        ImGuiLayer();
        ~ImGuiLayer() = default;

        virtual void OnAttach() override;
        virtual void OnDetach() override;
        virtual void OnEvent(Event& e) override;

        void Begin();
        void End();

        void BlockEvents(bool block) { m_BlockEvents = block; }
        void SetTheme(EditorThemes theme) { m_Theme = theme; SetThemeColors(); }
        EditorThemes GetTheme() { return m_Theme; }
    private:
        void SetThemeColors();
        void SetDarkThemeColors();
        void SetLightThemeColors();
    private:
        bool m_BlockEvents = true;
        float m_Time = 0.0f;
        EditorThemes m_Theme = EditorThemes::DarkTheme;
    };
}