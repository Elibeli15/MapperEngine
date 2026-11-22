#include <MapperGameEngine.h>
#include <MapperEngine/Core/EntryPoint.h>

#include "Test2D.h"

class App : public MapperEngine::Application
{
public:

	App(const MapperEngine::ApplicationSpecification& specification)
		: MapperEngine::Application(specification)
	{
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
