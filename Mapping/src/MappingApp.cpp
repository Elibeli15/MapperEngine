#include <MapperGameEngine.h>
#include <MapperEngine/Core/EntryPoint.h>

#include "EditorLayer.h"

namespace MapperEngine
{

	class Mapping : public Application
	{
		public:
		
		Mapping(const ApplicationSpecification& specification)
		: Application(specification)
		{
			//PushLayer(new ExampleLayer());
			PushLayer(new EditorLayer());
		}
		
		~Mapping()
		{
		}
	};
	
	Application* CreateApplication(ApplicationCommandLineArgs spec)
	{
		MAPPER_INFO("Application Creation!");
		ApplicationSpecification appSpec;
		appSpec.Name = "Mapping";
		appSpec.CommandLineArgs = spec;
		return new Mapping(appSpec);
	}
}