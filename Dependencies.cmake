set(GLFW_BUILD_EXAMPLES OFF)
set(GLFW_BUILD_TESTS OFF)
set(GLFW_BUILD_DOCS OFF)
set(GLFW_INSTALL OFF)

add_subdirectory(
    "${CMAKE_CURRENT_LIST_DIR}/Dependencies/GLFW"
    "${CMAKE_CURRENT_BINARY_DIR}/Dependencies/GLFW"
    EXCLUDE_FROM_ALL
)

add_subdirectory(
    "${CMAKE_CURRENT_LIST_DIR}/Dependencies/glm"
    "${CMAKE_CURRENT_BINARY_DIR}/Dependencies/glm"
    EXCLUDE_FROM_ALL
)

add_subdirectory(
    "${CMAKE_CURRENT_LIST_DIR}/Dependencies/glad/cmake"
    "${CMAKE_CURRENT_BINARY_DIR}/Dependencies/glad-generator"
    EXCLUDE_FROM_ALL
)

glad_add_library(glad STATIC REPRODUCIBLE API gl:core=4.6)