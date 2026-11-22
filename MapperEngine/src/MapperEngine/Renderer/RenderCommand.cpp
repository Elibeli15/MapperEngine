#include "mppch.h"
#include "MapperEngine/Renderer/RenderCommand.h"

#include "Platform/OpenGL/OpenGLRendererAPI.h"

namespace MapperEngine
{
    Scope<RendererAPI> RenderCommand::s_RendererAPI = RendererAPI::Create();
}