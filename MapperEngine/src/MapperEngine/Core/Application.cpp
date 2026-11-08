#include "mppch.h"
#include "MapperEngine/Core/Application.h"

#include "MapperEngine/Events/WindowEvents.h"
#include "MapperEngine/Core/Input.h"

#include "MapperEngine/Renderer/Renderer.h"

#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

namespace MapperEngine
{
	Application* Application::s_Application = nullptr;

	Application::Application(const ApplicationSpecification& specification)
		: m_Specification(specification)
	{
		MAPPER_PROFILE_FUNCTION();

		MAPPER_CORE_ASSERT(!s_Application, "Application already exists!");
		s_Application = this;

		// Set window title to app name if empty
		if (!m_Specification.WorkingDirectory.empty())
			std::filesystem::current_path(m_Specification.WorkingDirectory);

		m_Window = std::unique_ptr<Window>(Window::Create(WindowSpecification(m_Specification.Name)));
		m_Window->SetEventCallback(MAPPER_BIND_EVENT_FN(Application::OnEvent));

		Renderer::Init();

		m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);
	}

	Application::~Application()
	{
		MAPPER_PROFILE_FUNCTION();

		s_Application = nullptr;
	}

	void Application::PushLayer(Layer* layer)
	{
		MAPPER_PROFILE_FUNCTION();

		m_LayerStack.PushLayer(layer);
		layer->OnAttach();
	}

	void Application::PushOverlay(Layer* layer)
	{
		MAPPER_PROFILE_FUNCTION();

		m_LayerStack.PushOverlay(layer);
		layer->OnAttach();
	}
	
	void Application::Stop()
	{
		m_Running = false;
	}

	void Application::OnEvent(Event& e)
	{
		MAPPER_PROFILE_FUNCTION();

		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<MapperEngine::WindowCloseEvent>(MAPPER_BIND_EVENT_FN(Application::OnWindowClose));
		dispatcher.Dispatch<MapperEngine::WindowResizeEvent>(MAPPER_BIND_EVENT_FN(Application::OnWindowResize));

		QueueEvent(e);
	}

	void Application::Run()
	{
		MAPPER_PROFILE_FUNCTION();

		m_Running = true;

		float lastTime = GetTime();

		// Main Application loop
		while (m_Running)
		{
			MAPPER_PROFILE_SCOPE("RunLoop");
			AppTickEvent event;
			QueueEvent(event);

			if (m_Window->ShouldClose())
			{
				Stop();
				break;
			}

			float currentTime = GetTime();
			Timestep timestep = glm::clamp(currentTime - lastTime, 0.001f, 0.1f);
			lastTime = currentTime;

			// Main layer update here
			if (!m_Minimized)
			{
				{
					MAPPER_PROFILE_SCOPE("LayerStack OnUpdate");
					for (Layer* layer : m_LayerStack)
					{
						layer->OnUpdate(timestep);
						
						AppUpdateEvent event;
						QueueEvent(event);
					}
				}
					
				// NOTE: rendering can be done elsewhere (eg. render thread)
				m_ImGuiLayer->Begin();
				{
					MAPPER_PROFILE_SCOPE("LayerStack OnImGuiRender");
					for (Layer* layer : m_LayerStack)
					{
						layer->OnImGuiRender();
						
						AppRenderEvent event;
						QueueEvent(event);
					}
				}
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
		if (e.GetWidth() == 0 ||e.GetHeight() == 0)
		{
			m_Minimized = true;
			return false;
		}

		m_Minimized = false;
		Renderer::OnWindowResize(e.GetWidth(), e.GetHeight());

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