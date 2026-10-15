cmake_minimum_required(VERSION 3.20)

project(Architecture)

set(CMAKE_CXX_STANDARD 23)

# Generate compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Dependencies
include("${CMAKE_CURRENT_SOURCE_DIR}/Dependencies.cmake")

# Projects
add_subdirectory(MapperEngine)
add_subdirectory(App)