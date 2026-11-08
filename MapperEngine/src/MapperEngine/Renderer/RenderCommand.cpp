#include "mppch.h"
#include "MapperEngine/Renderer/RenderCommand.h"

#include "Platform/OpenGL/OpenGLRendererAPI.h"

namespace MapperEngine
{
    RendererAPI* RenderCommand::s_RendererAPI = new OpenGLRendererAPI;
}