#include "Layer.h"

#include "Application.h"

namespace Core
{
    void Layer::QueueTransition(std::unique_ptr<Layer> toLayer)
    {
        TransitionQueue_t transition;
        transition.activeLayer = this;
        transition.toLayer = std::move(toLayer);
        Application::Get().AddToTransitionQueue(std::move(transition));
    }
}