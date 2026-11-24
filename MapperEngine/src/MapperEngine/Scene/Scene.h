#pragma once
#include "entt.hpp"

#include "MapperEngine/Scene/Components.h"

#include "MapperEngine/Core/Timestep.h"

namespace MapperEngine
{
    class Entity;

    class Scene
    {
    public:
        Scene();
        ~Scene();

        Entity CreateEntity(const std::string& name = std::string());

        void OnUpdate(Timestep ts);
        void OnViewportResize(float width, float height);
    private:
        entt::registry m_Registry;
        float m_ViewportWidth = 0.0f, m_ViewportHeight = 0.0f;

        friend class Entity;
    };
}