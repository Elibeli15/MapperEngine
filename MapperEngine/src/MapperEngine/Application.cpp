#include "mppch.h"
#include "Application.h"

#include "Events/WindowEvents.h"
#include "Input.h"

#include "Renderer/Renderer.h"

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

namespace MapperEngine
{
	Application* Application::s_Application = nullptr;

	Application::Application(const ApplicationSpecification& specification)
		: m_Specification(specification), m_Camera(-1.0f, 1.0f, -1.0f, 1.0f)
	{
		MAPPER_CORE_ASSERT(!s_Application, "Application already exists!");
		s_Application = this;

		// Set window title to app name if empty
		if (!m_Specification.WorkingDirectory.empty())
			std::filesystem::current_path(m_Specification.WorkingDirectory);

		m_Window = std::unique_ptr<Window>(Window::Create());
		m_Window->SetEventCallback(MAPPER_BIND_EVENT_FN(Application::OnEvent));

		m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);

		m_VertexArray.reset(VertexArray::Create());

		float vertices[3 * 3] = {
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			 0.0f,  0.5f, 0.0f
		};

		m_VertexBuffer.reset(VertexBuffer::Create(vertices, sizeof(vertices)));
		BufferLayout layout = {
			{ ShaderDataType::Float3, "a_position" }
		};

		m_VertexBuffer->SetLayout(layout);
		m_VertexArray->AddVertexBuffer(m_VertexBuffer);

		uint32_t indices[3] = { 0, 1, 2 };
		m_IndexBuffer.reset(IndexBuffer::Create(indices, 3));
		m_VertexArray->SetIndexBuffer(m_IndexBuffer);

		std::string vertexSrc = R"(
			#version 330 core
			layout(location = 0) in vec3 a_Position;

			uniform mat4 u_ViewProjection;

			out vec3 v_Position;

			void main()
			{
				v_Position = a_Position;
				gl_Position = u_ViewProjection * vec4(a_Position, 1.0);
			}
		
		)";
		
		std::string fragmentSrc = R"(
			#version 330 core

			out vec4 color;
			in vec3 v_Position;

			void main()
			{
				color = vec4(v_Position + 0.5, 1.0);
			}
		
		)";

		m_Shader.reset(new Shader(vertexSrc, fragmentSrc));
	}

	Application::~Application()
	{
		m_Window->Destroy();

		glfwTerminate();

		s_Application = nullptr;
	}

	void Application::PushLayer(Layer* layer)
	{
		MAPPER_CORE_INFO("Pushing Layer: {0}", layer->GetName());
		m_LayerStack.PushLayer(layer);
		layer->OnAttach();
	}

	void Application::PushOverlay(Layer* layer)
	{
		MAPPER_CORE_INFO("Pushing Overlay: {0}", layer->GetName());
		m_LayerStack.PushOverlay(layer);
		layer->OnAttach();
	}
	
	void Application::Stop()
	{
		m_Running = false;
	}

	void Application::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<MapperEngine::WindowCloseEvent>(MAPPER_BIND_EVENT_FN(Application::OnWindowClose));
		dispatcher.Dispatch<MapperEngine::WindowResizeEvent>(MAPPER_BIND_EVENT_FN(Application::OnWindowResize));

		QueueEvent(e);
	}

	void Application::Run()
	{
		m_Running = true;

		float lastTime = GetTime();

		// Main Application loop
		while (m_Running)
		{
			AppTickEvent event;
			QueueEvent(event);

			glfwPollEvents();

			if (m_Window->ShouldClose())
			{
				Stop();
				break;
			}

			float currentTime = GetTime();
			float timestep = glm::clamp(currentTime - lastTime, 0.001f, 0.1f);
			lastTime = currentTime;

			RenderCommand::SetClearColor({0.1f, 0.1f, 0.1f, 1.0f});
			RenderCommand::Clear();

			Renderer::BeginScene(m_Camera);

			Renderer::Submit(m_Shader, m_VertexArray);
			
			Renderer::EndScene();

			// Main layer update here
			for (Layer* layer : m_LayerStack)
			{
				layer->OnUpdate(timestep);
				
				AppUpdateEvent event;
				QueueEvent(event);	
			}

			// NOTE: rendering can be done elsewhere (eg. render thread)
			m_ImGuiLayer->Begin();
			for (Layer* layer : m_LayerStack)
			{
				layer->OnRender();

				AppRenderEvent event;
				QueueEvent(event);
			}
			m_ImGuiLayer->End();

			m_Window->OnUpdate();

			DispatchEvents();

			//Transition Layers that have been queued for transition
			TransitionLayers([](Layer* activeLayer, std::unique_ptr<Layer> toLayer)
			{
				auto layerStack = Application::Get().m_LayerStack;
				for (auto layer : layerStack)
				{
					if (layer == activeLayer)
					{
						layer = toLayer.get();
						return;
					}
				}
			});
		}
	}

	bool Application::OnWindowClose(WindowCloseEvent& e)
	{
		m_Running = false;
		return true;
	}
    
	bool Application::OnWindowResize(WindowResizeEvent& e)
	{
		return false;
	}

		float Application::GetTime()
	{
		return (float)glfwGetTime();
	}

	void Application::DispatchEvents()
	{
		auto& eventStack = m_EventStack;
		for	(auto& event : eventStack)
		{
			RaiseEvent(*event);
		}
		if (!m_EventStack.empty())
		{
			m_EventStack.clear();
		}
	}

	void Application::RaiseEvent(Event& event)
	{
		for (auto layer = m_LayerStack.end(); layer != m_LayerStack.begin(); )
		{
			(*--layer)->OnEvent(event);
			if (event.IsHandled())
				break;
		}
		//MAPPER_CORE_TRACE("{}", event.ToString());
	}

	void Application::TransitionLayers(std::function<void(Layer* activeLayer, std::unique_ptr<Layer> toLayer)> func)
	{
		auto& transitionQueue = m_TransitionQueue;
		for (auto& tansition : transitionQueue)
		{
			func(std::move(tansition.activeLayer), std::move(tansition.toLayer));
		}
		if (!m_TransitionQueue.empty())
		{
			m_TransitionQueue.clear();
		}
	}

}