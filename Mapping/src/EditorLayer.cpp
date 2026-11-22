#include "EditorLayer.h"
#include "imgui/imgui.h"

#include <glm/gtc/type_ptr.hpp>

namespace MapperEngine
{

	
	EditorLayer::EditorLayer()
    : Layer("Test2D"), m_CameraController(1280.0f / 720.0f, true)
	{
	}
	
	void EditorLayer::OnAttach()
	{
		MAPPER_PROFILE_FUNCTION();
		
		m_Texture = Texture2D::Create("assets/textures/Scary_Bob.png");
		
		FramegbufferSpecification fbSpec;
		fbSpec.Width = 1280;
		fbSpec.Height = 720;
		m_Framebuffer = Framebuffer::Create(fbSpec);
		
		m_CameraController.SetZoomLevel(5.0f);
	}
	
	void EditorLayer::OnDetach()
	{
		MAPPER_PROFILE_FUNCTION();
		
	}
	
	void EditorLayer::OnUpdate(Timestep ts)
	{
		MAPPER_PROFILE_FUNCTION();
		
		// Update
		{
			MAPPER_PROFILE_SCOPE("Renderer Update");
			if (m_ViewportFocused)
			{
				m_CameraController.OnUpdate(ts);
				
				if (Input::IsKeyPressed(Key::F))
				rotation += 90.0f * ts;
				
				if (Input::IsKeyPressed(Key::Left))
				pos.x -= 1.0f * ts;
				if (Input::IsKeyPressed(Key::Right))
				pos.x += 1.0f * ts;
				if (Input::IsKeyPressed(Key::Up))
				pos.y += 1.0f * ts;
				if (Input::IsKeyPressed(Key::Down))
				pos.y -= 1.0f * ts;
			}
		}
		
		// Render
		Renderer2D::ResetStats();
		{
			MAPPER_PROFILE_SCOPE("Renderer Prep");
			m_Framebuffer->Bind();
			RenderCommand::SetClearColor({0.1f, 0.1f, 0.1f, 1.0f});
			RenderCommand::Clear();
		}
		
		{
			MAPPER_PROFILE_SCOPE("Renderer Draw");
			
			Renderer2D::BeginScene(m_CameraController.GetCamera());
			if (Input::IsKeyPressed(Key::Space))
			Renderer2D::DrawRotatedQuad(pos, { 0.25f, 0.25f }, glm::radians(rotation), { 0.2f, 0.3f, 0.8f, 1.0f });
			Renderer2D::DrawRotatedQuad({ 0.0f, -0.5f, -0.2f }, { 0.5f, 0.5f }, glm::radians(45.0f), m_Color);
			Renderer2D::DrawQuad({ 0.0f, 0.0f }, { 1.0f, 1.0f }, m_Texture);
			Renderer2D::EndScene();
			
			Renderer2D::BeginScene(m_CameraController.GetCamera());
			for (float y = -5.0f; y < 5.0f; y += 0.5f)
			{
				for (float x = -5.0f; x < 5.0f; x += 0.5f)
				{
					glm::vec4 color = { (x + 5.0f) / 10.0f, 0.4f, (y + 0.5f) / 10.0f, 0.5f };
					Renderer2D::DrawQuad({ x, y, -0.1f }, { 0.45f, 0.45f }, color);
				}	
			}
			Renderer2D::EndScene();
			m_Framebuffer->Unbind();
		}
	}
	
	void EditorLayer::OnImGuiRender()
	{
		MAPPER_PROFILE_FUNCTION();
		
		static bool dockspaceOpen = true;
		static bool opt_fullscreen = true;
		static bool opt_padding = false;
		static ImGuiDockNodeFlags dockspace_flags = ImGuiDockNodeFlags_None;
		
		// We are using the ImGuiWindowFlags_NoDocking flag to make the parent window not dockable into,
		// because it would be confusing to have two docking targets within each others.
		ImGuiWindowFlags window_flags = ImGuiWindowFlags_MenuBar | ImGuiWindowFlags_NoDocking;
		if (opt_fullscreen)
		{
			const ImGuiViewport* viewport = ImGui::GetMainViewport();
			ImGui::SetNextWindowPos(viewport->WorkPos);
			ImGui::SetNextWindowSize(viewport->WorkSize);
			ImGui::SetNextWindowViewport(viewport->ID);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowRounding, 0.0f);
			ImGui::PushStyleVar(ImGuiStyleVar_WindowBorderSize, 0.0f);
			window_flags |= ImGuiWindowFlags_NoTitleBar | ImGuiWindowFlags_NoCollapse | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove;
			window_flags |= ImGuiWindowFlags_NoBringToFrontOnFocus | ImGuiWindowFlags_NoNavFocus;
		}
		else
		{
			dockspace_flags &= ~ImGuiDockNodeFlags_PassthruCentralNode;
		}
		
		// When using ImGuiDockNodeFlags_PassthruCentralNode, DockSpace() will render our background
		// and handle the pass-thru hole, so we ask Begin() to not render a background.
		if (dockspace_flags & ImGuiDockNodeFlags_PassthruCentralNode)
        window_flags |= ImGuiWindowFlags_NoBackground;
		
		// Important: note that we proceed even if Begin() returns false (aka window is collapsed).
		// This is because we want to keep our DockSpace() active. If a DockSpace() is inactive,
		// all active windows docked into it will lose their parent and become undocked.
		// We cannot preserve the docking relationship between an active window and an inactive docking, otherwise
		// any change of dockspace/settings would lead to windows being stuck in limbo and never being visible.
		if (!opt_padding)
        ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
		ImGui::Begin("DockSpace Demo", &dockspaceOpen, window_flags);
		if (!opt_padding)
        ImGui::PopStyleVar();
		
		if (opt_fullscreen)
        ImGui::PopStyleVar(2);
		
		// Submit the DockSpace
		ImGuiIO& io = ImGui::GetIO();
		if (io.ConfigFlags & ImGuiConfigFlags_DockingEnable)
		{
			ImGuiID dockspace_id = ImGui::GetID("MyDockSpace");
			ImGui::DockSpace(dockspace_id, ImVec2(0.0f, 0.0f), dockspace_flags);
		}
		
		if (ImGui::BeginMenuBar())
		{
			if (ImGui::BeginMenu("File"))
			{
				if (ImGui::MenuItem("Exit")) Application::Get().Stop();
				ImGui::EndMenu();
			}
			
			ImGui::EndMenuBar();
		}
		
		ImGui::Begin("Settings");
		
		auto stats = Renderer2D::GetStats();
		ImGui::Text("Renderer2D Stats:");
		ImGui::Text("Draw Calls: %d", stats.DrawCalls);
		ImGui::Text("Quads: %d", stats.QuadCount);
		ImGui::Text("Vertices: %d", stats.GetTotalVertexCount());
		ImGui::Text("Indices: %d", stats.GetTotalIndexCount());
		
		ImGui::ColorEdit4("Color", glm::value_ptr(m_Color));

		ImGui::End();

		ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2{ 0, 0 });
		ImGui::Begin("Viewport");

		m_ViewportFocused = ImGui::IsWindowFocused();
		m_ViewportHovered = ImGui::IsWindowHovered();
		Application::Get().GetLayer<ImGuiLayer>()->BlockEvents(!m_ViewportFocused || !m_ViewportHovered);

		ImVec2 viewportPanelSize = ImGui::GetContentRegionAvail();
		if (m_ViewportSize != *((glm::vec2*)&viewportPanelSize))
		{
			m_Framebuffer->Resize(viewportPanelSize.x, viewportPanelSize.y);
			m_ViewportSize = { viewportPanelSize.x, viewportPanelSize.y };

			m_CameraController.OnResize(viewportPanelSize.x, viewportPanelSize.y);
		}
		ImTextureID textureID = m_Framebuffer->GetColorAttachmentRendererID();
		ImGui::Image(textureID, ImVec2{ m_ViewportSize.x, m_ViewportSize.y }, ImVec2{ 0, 1 }, ImVec2{ 1, 0 });
		ImGui::End();
		ImGui::PopStyleVar();

		
		ImGui::End();
	}
	
	void EditorLayer::OnEvent(Event& e)
	{
		m_CameraController.OnEvent(e);
	}
}