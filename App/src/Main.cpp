#include <MapperGameEngine.h>
#include <MapperEngine/Core/EntryPoint.h>

#include "Platform/OpenGL/OpenGLShader.h"

#include "imgui/imgui.h"

#include <glm/gtc/type_ptr.hpp>

#include "Test2D.h"

class ExampleLayer : public MapperEngine::Layer
{
public:
	ExampleLayer()
		: Layer("Example"), m_CameraController(1280.0f / 720.0f)
	{
		m_VertexArray = MapperEngine::VertexArray::Create();

		float vertices[5 * 4] = {
			-0.5f, -0.5f, 0.0f, 0.0f, 0.0f,
			 0.5f, -0.5f, 0.0f, 1.0f, 0.0f,
			 0.5f,  0.5f, 0.0f, 1.0f, 1.0f,
			-0.5f,  0.5f, 0.0f, 0.0f, 1.0f
		};

		MapperEngine::Ref<MapperEngine::VertexBuffer> vertexBuffer;
		vertexBuffer = MapperEngine::VertexBuffer::Create(vertices, sizeof(vertices));
		MapperEngine::BufferLayout layout = {
			{ MapperEngine::ShaderDataType::Float3, "a_Position" },
			{ MapperEngine::ShaderDataType::Float2, "a_TexCoord" }
		};

		vertexBuffer->SetLayout(layout);
		m_VertexArray->AddVertexBuffer(vertexBuffer);

		uint32_t indices[6] = { 0, 1, 2, 2, 3, 0 };
		MapperEngine::Ref<MapperEngine::IndexBuffer> indexBuffer;
		indexBuffer = MapperEngine::IndexBuffer::Create(indices, 6);
		m_VertexArray->SetIndexBuffer(indexBuffer);

		auto shader = m_ShaderLibrary.Load("assets/shaders/Texture.glsl");

		m_Texture = MapperEngine::Texture2D::Create("assets/textures/Scary_Bob.png");

		std::dynamic_pointer_cast<MapperEngine::OpenGLShader>(shader)->Bind();
		std::dynamic_pointer_cast<MapperEngine::OpenGLShader>(shader)->UploadUniformInt("u_Texture", 0);
	}

	void OnUpdate(MapperEngine::Timestep ts) override
	{
		// Update
		m_CameraController.OnUpdate(ts);

		// Render
		MapperEngine::RenderCommand::SetClearColor({0.1f, 0.1f, 0.1f, 1.0f});
		MapperEngine::RenderCommand::Clear();

		MapperEngine::Renderer::BeginScene(m_CameraController.GetCamera());

		auto shader = m_ShaderLibrary.Get("Texture");
		
		m_Texture->Bind();
		MapperEngine::Renderer::Submit(shader, m_VertexArray, glm::scale(glm::mat4(1.0f), glm::vec3(1.5f)));
			
		MapperEngine::Renderer::EndScene();
	}

	virtual void OnImGuiRender() override
	{
		ImGui::Begin("Settings");
		ImGui::ColorEdit3("Color", glm::value_ptr(m_Color));
		ImGui::End();
	}

	void OnEvent(MapperEngine::Event& e) override
	{
		m_CameraController.OnEvent(e);
	}

private:
	MapperEngine::ShaderLibrary m_ShaderLibrary;
    MapperEngine::Ref<MapperEngine::VertexArray> m_VertexArray;

	MapperEngine::Ref<MapperEngine::Texture2D> m_Texture;

    MapperEngine::OrthographicCameraController m_CameraController;

	glm::vec3 m_Color = { 0.3f, 0.3f, 0.3f };
};

class App : public MapperEngine::Application
{
public:

	App(const MapperEngine::ApplicationSpecification& specification)
		: MapperEngine::Application(specification)
	{
		//PushLayer(new ExampleLayer());
		PushLayer(new Test2D());
	}

	~App()
	{
	}
};

MapperEngine::Application* MapperEngine::CreateApplication(MapperEngine::ApplicationCommandLineArgs spec)
{
	MAPPER_INFO("Application Creation!");
	MapperEngine::ApplicationSpecification appSpec;
	appSpec.Name = "Architecture";
	appSpec.CommandLineArgs = spec;
	return new App(appSpec);
}
