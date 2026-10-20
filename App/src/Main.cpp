#include <MapperGameEngine.h>

class ExampleLayer : public MapperEngine::Layer
{
public:
	ExampleLayer()
		:Layer("Example")
	{

	}

	void OnUpdate(float dt) override
	{
		//MAPPER_INFO("AxampleLayer::Update");
	}

	void OnEvent(MapperEngine::Event& e)
	{
		//if (e.IsInCategory(MapperEngine::EventCategoryMouseButton) || e.IsInCategory(MapperEngine::EventCategoryKeyboard))
		//	MAPPER_TRACE("Event: {0}", e.ToString());
	}
};

class App : public MapperEngine::Application
{
public:

	App()
	{
		MAPPER_INFO("Pushing Layers!");
		PushLayer(new ExampleLayer());
		PushOverlay(new MapperEngine::ImGuiLayer());
		MAPPER_INFO("Done Pushing Layers!");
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
	return new App();
}
