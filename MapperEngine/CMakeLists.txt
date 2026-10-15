#
# MapperEngine
#

set(SOURCES
vendor/stb/stb_image.h
vendor/stb/stb_image.cpp
src/mppch.h
src/MapperEngine/Core.h
src/MapperEngine/Entrypoint.h
src/MapperEngine/Application.h
src/MapperEngine/Application.cpp
src/MapperEngine/Window.h
src/MapperEngine/Layer.h
src/MapperEngine/Layer.cpp
src/MapperEngine/Log.h
src/MapperEngine/Log.cpp
src/MapperEngine/Events/Event.h
src/MapperEngine/Events/WindowEvents.h
src/MapperEngine/Events/InputEvents.h
src/MapperEngine/Renderer/Renderer.h
src/MapperEngine/Renderer/Renderer.cpp
src/MapperEngine/Renderer/Shader.h
src/MapperEngine/Renderer/Shader.cpp
src/MapperEngine/Renderer/GLUtils.h
src/MapperEngine/Renderer/GLUtils.cpp
src/Platform/Windows/WindowsWindow.cpp
src/Platform/Windows/WindowsWindow.h
)

add_library(MapperEngine STATIC)

target_sources(MapperEngine PRIVATE ${SOURCES})

# Match VS filters to directory structure on disk
source_group(TREE "${CMAKE_CURRENT_SOURCE_DIR}" FILES ${SOURCES})

add_compile_definitions(
    GLFW_INCLUDE_NONE
)

target_link_libraries(MapperEngine glfw)
target_link_libraries(MapperEngine glad)
target_link_libraries(MapperEngine glm)

target_include_directories(MapperEngine PUBLIC "src" "vendor/stb")