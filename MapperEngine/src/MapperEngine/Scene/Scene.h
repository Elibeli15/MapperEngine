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
    private:
        entt::registry m_Registry;

        friend class Entity;
    };
}