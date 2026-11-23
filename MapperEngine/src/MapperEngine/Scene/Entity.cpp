#include "mppch.h"
#include "MapperEngine/Scene/Entity.h"

namespace MapperEngine
{
    Entity::Entity(entt::entity handle, Scene* scene)
        : m_EntityHandle(handle), m_Scene(scene)
    {
    }
}