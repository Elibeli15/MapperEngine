#pragma once

#include "MapperEngine/Core/Core.h"
#include "MapperEngine/Scene/Scene.h"
#include "MapperEngine/Scene/Entity.h"

namespace MapperEngine
{
    class SceneHierarchyPanel
    {
    public:
        SceneHierarchyPanel() = default;
        SceneHierarchyPanel(const Ref<Scene>& context);

        void SetContext(const Ref<Scene>& context);

        void OnImguiRender();

        void SetSelectedEntity(Entity entity);
        Entity GetSelectedEntity() const { return m_SelectionContext; }
    private:
        void DrawEntityNode(Entity entity);
        void DrawComponents(Entity entity);
    private:
        Ref<Scene> m_Context;
        Entity m_SelectionContext;
    };
}