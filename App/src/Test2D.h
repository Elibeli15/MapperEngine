#pragma once
#include <MapperGameEngine.h>

class Test2D : public MapperEngine::Layer
{
public:
    Test2D();
    virtual ~Test2D() = default;

    virtual void OnAttach() override;
    virtual void OnDetach() override;

    void OnUpdate(MapperEngine::Timestep ts) override;
    virtual void OnImGuiRender() override;
    void OnEvent(MapperEngine::Event& e) override;
private:
    MapperEngine::OrthographicCameraController m_CameraController;
    MapperEngine::Ref<MapperEngine::Texture2D> m_Texture;

    glm::vec4 m_Color = { 0.3f, 0.3f, 0.3f, 1.0f };
    float rotation  = 0.0f;
    glm::vec2 pos = { 3.0f, 3.0f };
};