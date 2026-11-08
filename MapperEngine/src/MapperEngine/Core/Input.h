#pragma once

#include "MapperEngine/Core/Core.h"
#include "MapperEngine/Core/KeyCodes.h"

namespace MapperEngine
{
     
    class Input
    {
    public:
        inline static bool IsKeyPressed(KeyCode keycode) { return s_Instance->IsKeyPressedImpl(keycode); }
        
        inline static bool IsMouseButtonPressed(KeyCode button) { return s_Instance->IsMouseButtonPressed(button); }
        inline static std::pair<float, float> GetMousePosition() { return s_Instance->GetMousePositionImpl(); }
        inline static float GetMouseX() { return s_Instance->GetMouseXImpl(); }
        inline static float GetMouseY() { return s_Instance->GetMouseYImpl(); }
    protected:
        virtual bool IsKeyPressedImpl(KeyCode keycodey) = 0;
        virtual bool IsMouseButtonPressedImpl(KeyCode button) = 0;
        virtual std::pair<float, float> GetMousePositionImpl() = 0;
        virtual float GetMouseXImpl() = 0;
        virtual float GetMouseYImpl() = 0;
    private:
        static Input* s_Instance;
    };

}