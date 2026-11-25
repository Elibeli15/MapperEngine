#pragma once

#include "MapperEngine/Renderer/OrthographicCamera.h"

namespace MapperEngine
{
    class SceneCamera : public OrthographicCamera
    {
    public:
        SceneCamera();
        virtual ~SceneCamera() = default;

        void SetOrthographic(float size, float nearClip, float farClip);

        void SetViewportSize(float width, float height);

        float GetSize() const { return m_Size; }
        void SetSize(float size) { m_Size = size; RecalculateProjection(); }

        float GetNearClip() const { return m_Near; }
        void SetNearClip(float nearClip) { m_Near = nearClip; RecalculateProjection(); }
        
        float GetFarClip() const { return m_Far; }
        void SetFarClip(float farClip) { m_Far = farClip; RecalculateProjection(); }
        private:
        void RecalculateProjection();
    private:
        float m_Size = 10.0f;
        float m_Near = -1.0f, m_Far = 1.0f;

        float m_AspectRatio = 0.0f;
    };
}