#include "mppch.h"
#include "MapperEngine/Core/Input.h"

#include "MapperEngine/Core/Application.h"
#include <GLFW/glfw3.h>

namespace MapperEngine
{
    bool Input::IsKeyPressed(KeyCode keycode)
    {
        auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
        auto status = glfwGetKey(window, keycode);
        return status == GLFW_PRESS || status == GLFW_REPEAT;
    }

    bool Input::IsMouseButtonPressed(KeyCode button)
    {
        auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
        auto status = glfwGetMouseButton(window, button);
        return status == GLFW_PRESS;
    }

    std::pair<float, float> Input::GetMousePosition()
    {
        auto window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
        double xpos, ypos;
        glfwGetCursorPos(window, &xpos, &ypos);

        return { (float)xpos, (float)ypos };
    }

    float Input::GetMouseX()
    {
        auto[x, y] = GetMousePosition();
        return x;
    }

    float Input::GetMouseY()
    {
        auto[x, y] = GetMousePosition();
        return y;
    }
}