#pragma once
#include <MapperGameEngine.h>
#include "Panels/SceneHierarchyPanel.h"

#include "MapperEngine/Renderer/EditorCamera.h"

namespace MapperEngine
{    
    class EditorLayer : public Layer
    {
    public:
        EditorLayer();
        virtual ~EditorLayer() = default;
        
        virtual void OnAttach() override;
        virtual void OnDetach() override;
        
        void OnUpdate(Timestep ts) override;
        virtual void OnImGuiRender() override;
        void OnEvent(Event& e) override;
    private:
        bool OnKeyPressed(KeyPressedEvent& e);
        bool OnMouseButtonPressed(MouseButtonPressedEvent& e);

        void NewScene();
        void OpenScene();
        void SaveSceneAs();
    private:
        Ref<Framebuffer> m_Framebuffer;

        Ref<Scene> m_ActiveScene;
        Entity m_SquareEntity;
        Entity m_CameraEntity;
        Entity m_HoveredEntity;

        EditorCamera m_EditorCamera;

        glm::vec4 m_BackgroundCol = { 0.1f, 0.1f, 0.1f, 1 };

        bool m_ViewportFocused = false, m_ViewportHovered = false;
        glm::vec2 m_ViewportSize = { 0.0f, 0.0f };
        glm::vec2 m_ViewportBounds[2];

        int m_GizmoType = -1;

        // Panels
        SceneHierarchyPanel m_SceneHierarchyPanel;
    };
}