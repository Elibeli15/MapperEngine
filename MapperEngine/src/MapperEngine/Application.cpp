#include "mppch.h"
#include "Application.h"

#include "Renderer/GLUtils.h"
#include "Events/WindowEvents.h"

#include <glm/glm.hpp>

namespace MapperEngine
{

#define BIND_EVENT_FN(x) std::bind(&Application::x, this, std::placeholders::_1)

	static Application* s_Application = nullptr;

	Application::Application(const ApplicationSpecification& specification)
		: m_Specification(specification)
	{
		s_Application = this;

		// Set window title to app name if empty
		if (m_Specification.WindowSpec.Title.empty())
			m_Specification.WindowSpec.Title = m_Specification.Name;

		m_Window = std::unique_ptr<Window>(Window::Create(m_Specification.WindowSpec));
		//m_Window->SetEventCallback([this](Event& event) { RaiseEvent(event); });
		m_Window->SetEventCallback([this](Event& event) { QueueEvent(event); });

		Renderer::Utils::InitOpenGLDebugMessageCallback();
	}

	Application::~Application()
	{
		m_Window->Destroy();

		glfwTerminate();

		s_Application = nullptr;
	}

	void Application::PushLayer(Layer* layer)
	{
		m_LayerStack.PushLayer(layer);
		layer->OnAttach();
	}

	void Application::PushOverlay(Layer* layer)
	{
		m_LayerStack.PushOverlay(layer);
		layer->OnAttach();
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

			// Main layer update here
			for (Layer* layer : m_LayerStack)
			{
				layer->OnUpdate(timestep);
				
				AppUpdateEvent event;
				QueueEvent(event);	
			}

			// NOTE: rendering can be done elsewhere (eg. render thread)
			for (Layer* layer : m_LayerStack)
			{
				layer->OnRender();

				AppRenderEvent event;
				QueueEvent(event);
			}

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

	void Application::Stop()
	{
		m_Running = false;
	}

	void Application::RaiseEvent(Event& event)
	{
		for (auto layer = m_LayerStack.end(); layer != m_LayerStack.begin(); )
		{
			(*--layer)->OnEvent(event);
			if (event.IsHandled())
				break;
		}
		MAPPER_CORE_TRACE("{}", event.ToString());
	}

	glm::vec2 Application::GetFramebufferSize() const
	{
		return m_Window->GetFramebufferSize();
	}

	Application& Application::Get()
	{
		assert(s_Application);
		return *s_Application;
	}

	float Application::GetTime()
	{
		return (float)glfwGetTime();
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