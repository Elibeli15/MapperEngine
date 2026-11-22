#include "mppch.h"
#include "MapperEngine/Core/Window.h"
#include "Platform/Windows/WindowsWindow.h"

namespace MapperEngine
{
    Scope<Window> Window::Create(const WindowSpecification& props)
    {
    #ifdef MAPPER_PLATFORM_WINDOWS
		return CreateScope<WindowsWindow>(props);
	#else
		MAPPER_CORE_ASSERT(false, "Unknown platform!");
		return nullptr;
	#endif
    }
}