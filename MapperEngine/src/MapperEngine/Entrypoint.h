#pragma once

#ifdef MAPPER_PLATFORM_WINDOWS

extern MapperEngine::Application* MapperEngine::CreateApplication();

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
	auto app = MapperEngine::CreateApplication();
	app->Run();
	delete app;
}

#endif