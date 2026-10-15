#include <MapperGameEngine.h>

#include "AppLayer.h"
#include "OverlayLayer.h"

class App : public MapperEngine::Application
{
public:
	App(const MapperEngine::ApplicationSpecification& specification)
	{
		PushLayer(new AppLayer());
		PushLayer(new OverlayLayer());
		
	}

	~App()
	{

	}
};

MapperEngine::Application* MapperEngine::CreateApplication()
{
	MapperEngine::ApplicationSpecification appSpec;
	appSpec.Name = "Architecture";
	appSpec.WindowSpec.Width = 1920;
	appSpec.WindowSpec.Height = 1080;
	return new App(appSpec);
}
