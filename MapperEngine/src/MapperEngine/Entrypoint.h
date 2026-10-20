#pragma once

#ifdef MAPPER_PLATFORM_WINDOWS

extern MapperEngine::Application* MapperEngine::CreateApplication(MapperEngine::ApplicationCommandLineArgs args);

int main(int argc, char** argv)
{
	/*
	MapperEngine::ApplicationSpecification appSpec;
	appSpec.Name = "Architecture";
	appSpec.WindowSpec.Width = 1920;
	appSpec.WindowSpec.Height = 1080;

	MapperEngine::Application application(appSpec);
	application.Run();
	*/

	MapperEngine::Log::Init();
	MAPPER_CORE_WARN("Logger Initialized!");

	MapperEngine::ApplicationCommandLineArgs args;
	args.Count = argc;
	args.Args = argv;
	auto app = MapperEngine::CreateApplication(args);
	app->Run();
	delete app;
}

#endif