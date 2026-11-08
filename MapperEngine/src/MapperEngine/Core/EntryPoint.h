#pragma once
#include "MapperEngine/Core/Core.h"
#include "MapperEngine/Core/Application.h"

#ifdef MAPPER_PLATFORM_WINDOWS

extern MapperEngine::Application* MapperEngine::CreateApplication(MapperEngine::ApplicationCommandLineArgs args);

int main(int argc, char** argv)
{
	MapperEngine::Log::Init();

	MAPPER_PROFILE_BEGIN_SESSION("Startup", "MapperEngineProfile-Startup.json");
	auto app = MapperEngine::CreateApplication({ argc, argv });
	MAPPER_PROFILE_END_SESSION();
	
	MAPPER_PROFILE_BEGIN_SESSION("Runtime", "MapperEngineProfile-Runtime.json");
	app->Run();
	MAPPER_PROFILE_END_SESSION();

	MAPPER_PROFILE_BEGIN_SESSION("Shutdown", "MapperEngineProfile-Shutdown.json");
	delete app;
	MAPPER_PROFILE_END_SESSION();
}

#endif