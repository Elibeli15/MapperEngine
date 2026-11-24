#include "mppch.h"
#include "MapperEngine/Scene/SceneCamera.h"

namespace MapperEngine
{
    SceneCamera::SceneCamera()
    {
        RecalculateProjection();
    }

    void SceneCamera::SetOrthographic(float size, float nearClip, float farClip)
    {
        m_Size = size;
        m_Near = nearClip;
        m_Far = farClip;
    }

    void SceneCamera::SetViewportSize(float width, float height)
    {
        m_AspectRatio = width / height;
        RecalculateProjection();
    }

    void SceneCamera::RecalculateProjection()
    {
        float left = -m_Size * m_AspectRatio * 0.5f;
        float right = m_Size * m_AspectRatio * 0.5f;
        float bottom = -m_Size * 0.5f;
        float top = m_Size * 0.5f;

        SetProjection(left, right, bottom, top, m_Near, m_Far);
    }

}