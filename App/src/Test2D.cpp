#include "Test2D.h"
#include "imgui/imgui.h"

#include <glm/gtc/type_ptr.hpp>

Test2D::Test2D()
    : Layer("Test2D"), m_CameraController(1280.0f / 720.0f, true)
{
}

void Test2D::OnAttach()
{
	MAPPER_PROFILE_FUNCTION();

	m_Texture = MapperEngine::Texture2D::Create("assets/textures/Scary_Bob.png");

	m_CameraController.SetZoomLevel(5.0f);
}

void Test2D::OnDetach()
{
	MAPPER_PROFILE_FUNCTION();

}

void Test2D::OnUpdate(MapperEngine::Timestep ts)
{
	MAPPER_PROFILE_FUNCTION();

    // Update
	{
		MAPPER_PROFILE_SCOPE("Renderer Update");
		m_CameraController.OnUpdate(ts);

		if (MapperEngine::Input::IsKeyPressed(MapperEngine::Key::F))
			rotation += 90.0f * ts;
		
		if (MapperEngine::Input::IsKeyPressed(MapperEngine::Key::Left))
			pos.x -= 1.0f * ts;
		if (MapperEngine::Input::IsKeyPressed(MapperEngine::Key::Right))
			pos.x += 1.0f * ts;
		if (MapperEngine::Input::IsKeyPressed(MapperEngine::Key::Up))
			pos.y += 1.0f * ts;
		if (MapperEngine::Input::IsKeyPressed(MapperEngine::Key::Down))
			pos.y -= 1.0f * ts;
	}
	
	// Render
	MapperEngine::Renderer2D::ResetStats();
	{
		MAPPER_PROFILE_SCOPE("Renderer Prep");
		MapperEngine::RenderCommand::SetClearColor({0.1f, 0.1f, 0.1f, 1.0f});
		MapperEngine::RenderCommand::Clear();
	}
	
	{
		MAPPER_PROFILE_SCOPE("Renderer Draw");

		MapperEngine::Renderer2D::BeginScene(m_CameraController.GetCamera());
		if (MapperEngine::Input::IsKeyPressed(MapperEngine::Key::Space))
			MapperEngine::Renderer2D::DrawRotatedQuad(pos, { 0.25f, 0.25f }, glm::radians(rotation), { 0.2f, 0.3f, 0.8f, 1.0f });
		MapperEngine::Renderer2D::DrawRotatedQuad({ 0.0f, -0.5f, -0.2f }, { 0.5f, 0.5f }, glm::radians(45.0f), m_Color);
		MapperEngine::Renderer2D::DrawQuad({ 0.0f, 0.0f }, { 1.0f, 1.0f }, m_Texture);
		MapperEngine::Renderer2D::EndScene();
		
		MapperEngine::Renderer2D::BeginScene(m_CameraController.GetCamera());
		for (float y = -5.0f; y < 5.0f; y += 0.5f)
		{
			for (float x = -5.0f; x < 5.0f; x += 0.5f)
			{
				glm::vec4 color = { (x + 5.0f) / 10.0f, 0.4f, (y + 0.5f) / 10.0f, 0.5f };
				MapperEngine::Renderer2D::DrawQuad({ x, y, -0.1f }, { 0.45f, 0.45f }, color);
			}	
		}
		MapperEngine::Renderer2D::EndScene();
	}
}

void Test2D::OnImGuiRender()
{
	MAPPER_PROFILE_FUNCTION();

	ImGui::Begin("Settings");

	auto stats = MapperEngine::Renderer2D::GetStats();
	ImGui::Text("Renderer2D Stats:");
	ImGui::Text("Draw Calls: %d", stats.DrawCalls);
	ImGui::Text("Quads: %d", stats.QuadCount);
	ImGui::Text("Vertices: %d", stats.GetTotalVertexCount());
	ImGui::Text("Indices: %d", stats.GetTotalIndexCount());

	ImGui::ColorEdit4("Color", glm::value_ptr(m_Color));

    ImGui::End();
}

void Test2D::OnEvent(MapperEngine::Event& e)
{
    m_CameraController.OnEvent(e);
}