#pragma once
#include <MapperGameEngine.h>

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
        OrthographicCameraController m_CameraController;
        Ref<Texture2D> m_Texture;
        Ref<Framebuffer> m_Framebuffer;

        bool m_ViewportFocused = false, m_ViewportHovered = false;
        glm::vec2 m_ViewportSize = { 0.0f, 0.0f };
        
        glm::vec4 m_Color = { 0.3f, 0.3f, 0.3f, 1.0f };
        float rotation  = 0.0f;
        glm::vec2 pos = { 3.0f, 3.0f };
    };
}