#include "AppLayer.h"

#include "VoidLayer.h"

#include "MapperEngine/Application.h"

#include "MapperEngine/Renderer/Renderer.h"
#include "MapperEngine/Renderer/Shader.h"

#include <glm/glm.hpp>

#include <iostream>

AppLayer::AppLayer()
{
	//std::cout << "Created new AppLayer!\n";
	MAPPER_INFO("AppLayer Creation!");
	
	// Create shaders
	MAPPER_INFO("Shaders Creation!");
	m_Shader = Renderer::CreateGraphicsShader("Shaders/Fullscreen.vert.glsl", "Shaders/Flame.frag.glsl");
	MAPPER_INFO("Shaders Created!");
	
	// Create geometry
	MAPPER_INFO("VertexArray Creation!");
	GLFWwindow* current = glfwGetCurrentContext();
	if (current == nullptr)
		MAPPER_ERROR("Current context is null!");
	std::cout << glGetString(GL_VERSION) << std::endl;
	glCreateVertexArrays(1, &m_VertexArray);
	MAPPER_INFO("Buffer Creation!");
	glCreateBuffers(1, &m_VertexBuffer);
	MAPPER_INFO("Geometry Created!");
	
	struct Vertex
	{
		glm::vec2 Position;
		glm::vec2 TexCoord;
	};
	MAPPER_INFO("Vertex Declared!");
	
	Vertex vertices[] = {
		{ {-1.0f, -1.0f }, { 0.0f, 0.0f } },  // Bottom-left
		{ { 3.0f, -1.0f }, { 2.0f, 0.0f } },  // Bottom-right
		{ {-1.0f,  3.0f }, { 0.0f, 2.0f } }   // Top-left
	};
	MAPPER_INFO("Verteices Declared!");
	
	glNamedBufferData(m_VertexBuffer, sizeof(vertices), vertices, GL_STATIC_DRAW);
	MAPPER_INFO("Buffered Named Data!");
	
	// Bind the VBO to VAO at binding index 0
	glVertexArrayVertexBuffer(m_VertexArray, 0, m_VertexBuffer, 0, sizeof(Vertex));
	MAPPER_INFO("Bound VBO to VAO at index 0!");
	
	// Enable attributes
	glEnableVertexArrayAttrib(m_VertexArray, 0); // position
	glEnableVertexArrayAttrib(m_VertexArray, 1); // uv
	MAPPER_INFO("Enabled Attributes!");
	
	// Format: location, size, type, normalized, relative offset
	glVertexArrayAttribFormat(m_VertexArray, 0, 2, GL_FLOAT, GL_FALSE, static_cast<GLuint>(offsetof(Vertex, Position)));
	glVertexArrayAttribFormat(m_VertexArray, 1, 2, GL_FLOAT, GL_FALSE, static_cast<GLuint>(offsetof(Vertex, TexCoord)));
	MAPPER_INFO("Formatted!");

	// Link attribute locations to binding index 0
	glVertexArrayAttribBinding(m_VertexArray, 0, 0);
	glVertexArrayAttribBinding(m_VertexArray, 1, 0);
	MAPPER_INFO("AppLayer Created!");
}

AppLayer::~AppLayer()
{
	glDeleteVertexArrays(1, &m_VertexArray);
	glDeleteBuffers(1, &m_VertexBuffer);

	glDeleteProgram(m_Shader);
}

void AppLayer::OnAttach()
{
	MAPPER_INFO("AppLayer Attached!");
}

void AppLayer::OnEvent(MapperEngine::Event& event)
{
	//std::cout << event.ToString() << '\n';

	MapperEngine::EventDispatcher dispatcher(event);
	dispatcher.Dispatch<MapperEngine::MouseButtonPressedEvent>([this](MapperEngine::MouseButtonPressedEvent& e) { return OnMouseButtonPressed(e); });
	dispatcher.Dispatch<MapperEngine::MouseMovedEvent>([this](MapperEngine::MouseMovedEvent& e) { return OnMouseMoved(e); });
	dispatcher.Dispatch<MapperEngine::WindowCloseEvent>([this](MapperEngine::WindowCloseEvent& e) { return OnWindowClosed(e); });
}

void AppLayer::OnUpdate(float ts)
{
	m_Time += ts;
}

void AppLayer::OnRender()
{
	glUseProgram(m_Shader);

	// Uniforms
	glUniform1f(0, m_Time);

	glm::vec2 framebufferSize = MapperEngine::Application::Get().GetWindow().GetFramebufferSize();
	glUniform2f(1, framebufferSize.x, framebufferSize.y);
	
	glUniform2f(2, m_FlamePosition.x, m_FlamePosition.y);

	glViewport(0, 0, static_cast<GLsizei>(framebufferSize.x), static_cast<GLsizei>(framebufferSize.y));

	// Render
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glBindVertexArray(m_VertexArray);
	glDrawArrays(GL_TRIANGLES, 0, 3);
}

bool AppLayer::OnMouseButtonPressed(MapperEngine::MouseButtonPressedEvent& event)
{
	glm::vec2 framebufferSize = MapperEngine::Application::Get().GetWindow().GetFramebufferSize();
	float aspectRatio = framebufferSize.x / framebufferSize.y;
	glm::vec2 normalizedMousePos = (m_MousePosition / framebufferSize) * 2.0f - 1.0f;
	normalizedMousePos.x *= aspectRatio;
	normalizedMousePos.y *= -1.0f;
	normalizedMousePos.y += 0.7f;

	m_FlamePosition = -normalizedMousePos;

	return false;
}

bool AppLayer::OnMouseMoved(MapperEngine::MouseMovedEvent& event)
{
	m_MousePosition = { static_cast<float>(event.GetX()), static_cast<float>(event.GetY()) };

	return false;
}

bool AppLayer::OnWindowClosed(MapperEngine::WindowCloseEvent& event)
{
	std::cout << "Window Closed!\n";

	return false;
}
