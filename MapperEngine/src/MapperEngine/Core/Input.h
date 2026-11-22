#pragma once

#include "MapperEngine/Core/Core.h"
#include "MapperEngine/Core/KeyCodes.h"

namespace MapperEngine
{
     
    class Input
    {
    public:
        static bool IsKeyPressed(KeyCode keycode);

        static bool IsMouseButtonPressed(KeyCode button);
        static std::pair<float, float> GetMousePosition();
        static float GetMouseX();
        static float GetMouseY();
    };

}