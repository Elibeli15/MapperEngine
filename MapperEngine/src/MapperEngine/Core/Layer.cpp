#include "mppch.h"

#include "MapperEngine/Core/Layer.h"
#include "MapperEngine/Core/Application.h"

namespace MapperEngine
{
    Layer::Layer(const std::string& debugName)
        : m_DebugName(debugName)
    {
    }

    void Layer::QueueTransition(std::unique_ptr<Layer> toLayer)
    {
        MAPPER_PROFILE_FUNCTION();

        TransitionQueue_t transition;
        transition.activeLayer = this;
        transition.toLayer = std::move(toLayer);
        Application::Get().AddToTransitionQueue(std::move(transition));
    }
}