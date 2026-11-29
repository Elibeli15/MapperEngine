workspace "MapperEngine"
    architecture "x64"
    startproject "Mapping"

    configurations
    {
        "Debug",
        "Release",
        "Dist"
    }

outputdir = "%{cfg.buildcfg}-%{cfg.system}-%{cfg.architecture}"

--Include directories relative to root folder (solution directory)
IncludeDir = {}
IncludeDir["GLFW"] = "%{wks.location}/MapperEngine/vendor/GLFW/include"
IncludeDir["Glad"] = "%{wks.location}/MapperEngine/vendor/glad/include"
IncludeDir["ImGui"] = "%{wks.location}/MapperEngine/vendor/imgui"
IncludeDir["glm"] = "%{wks.location}/MapperEngine/vendor/glm"
IncludeDir["stb_image"] = "%{wks.location}/MapperEngine/vendor/stb_image"
IncludeDir["entt"] = "%{wks.location}/MapperEngine/vendor/EnTT/include"
IncludeDir["yaml_cpp"] = "%{wks.location}/MapperEngine/vendor/yaml-cpp/include"
IncludeDir["ImGuizmo"] = "%{wks.location}/MapperEngine/vendor/ImGuizmo/src"

group "Dependencies"
        include "MapperEngine/vendor/GLFW"
        include "MapperEngine/vendor/glad"
        include "MapperEngine/vendor/imgui"
        include "MapperEngine/vendor/yaml-cpp"
group ""

group "Core"
    include "MapperEngine"
group ""

group "Tools"
    include "Mapping"
group ""

group "Misc"
    include "App"
group ""
