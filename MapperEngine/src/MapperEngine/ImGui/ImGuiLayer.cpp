#include "mppch.h"
#include "ImGuiLayer.h"

#include "MapperEngine/Application.h"

#include <imgui.h>
#include <imgui_internal.h>

#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>
//#include <backends/imgui_impl_opengl3_loader.h>

//#include "Platform/OpenGL/ImGuiOpenGLRenderer.h"
//#include "Platform/OpenGL/ImGuiOpenGLRendererLoader.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>

namespace MapperEngine
{
    ImGuiLayer::ImGuiLayer()
        :Layer("ImGuiLayer")
    {

    }

    void ImGuiLayer::OnAttach()
    {
        ImGui::CreateContext();
        ImGui::StyleColorsDark();

        ImGuiIO& io = ImGui::GetIO();
        io.BackendFlags |= ImGuiBackendFlags_HasMouseCursors;
        io.BackendFlags |= ImGuiBackendFlags_HasSetMousePos;

        Application& app = Application::Get();
        GLFWwindow* window = app.GetWindow().GetHandle();

        ImGui_ImplGlfw_InitForOpenGL(window, true);
        ImGui_ImplOpenGL3_Init("#version 410");
        MAPPER_CORE_INFO("ImGuiLayer Attached!");
    }

    void ImGuiLayer::OnDetach()
    {

    }
    
    void ImGuiLayer::OnUpdate(float dt)
    {
        ImGuiIO& io = ImGui::GetIO();
        Application& app = Application::Get();
        io.DisplaySize = ImVec2(app.GetWindow().GetWidth(), app.GetWindow().GetHeight());
        
        io.DeltaTime = dt;

        ImGui_ImplGlfw_NewFrame();
        ImGui_ImplOpenGL3_NewFrame();
        ImGui::NewFrame();

        static bool show = true;
        ImGui::ShowDemoWindow(&show);

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
    }

    void ImGuiLayer::OnEvent(Event& event)
    {
        
    }
}