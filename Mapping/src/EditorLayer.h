#pragma once
#include <MapperGameEngine.h>

#include "Panels/SceneHierarchyPanel.h"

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

        void NewScene();
        void OpenScene();
        void SaveSceneAs();
    private:
        OrthographicCameraController m_CameraController;
        Ref<Framebuffer> m_Framebuffer;

        Ref<Scene> m_ActiveScene;
        MapperEngine::Entity m_SquareEntity;
        MapperEngine::Entity m_CameraEntity;

        glm::vec4 m_BackgroundCol = {0.1f, 0.1f, 0.1f, 1.0f};

        bool m_ViewportFocused = false, m_ViewportHovered = false;
        glm::vec2 m_ViewportSize = { 0.0f, 0.0f };

        int m_GizmoType = -1;

        // Panels
        SceneHierarchyPanel m_SceneHierarchyPanel;
    };
}