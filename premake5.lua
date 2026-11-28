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
IncludeDir["GLFW"] = "MapperEngine/vendor/GLFW/include"
IncludeDir["Glad"] = "MapperEngine/vendor/glad/include"
IncludeDir["ImGui"] = "MapperEngine/vendor/imgui"
IncludeDir["glm"] = "MapperEngine/vendor/glm"
IncludeDir["stb_image"] = "MapperEngine/vendor/stb_image"
IncludeDir["entt"] = "MapperEngine/vendor/EnTT/include"
IncludeDir["yaml_cpp"] = "MapperEngine/vendor/yaml-cpp/include"

group "Dependencies"
        include "MapperEngine/vendor/GLFW"
        include "MapperEngine/vendor/glad"
        include "MapperEngine/vendor/imgui"
        include "MapperEngine/vendor/yaml-cpp"
group ""

project "MapperEngine"
    location "MapperEngine"
    kind "StaticLib"
    language "C++"
    cppdialect "C++20"
    staticruntime "on"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    pchheader "mppch.h"
    
    files
    {
        "%{prj.name}/src/**.h",
        "%{prj.name}/src/**.cpp",
        "%{prj.name}/vendor/stb_image/**.h",
		"%{prj.name}/vendor/stb_image/**.cpp",
		"%{prj.name}/vendor/glm/glm/**.hpp",
		"%{prj.name}/vendor/glm/glm/**.inl"
    }

    defines
    {
        "_CRT_SECURE_NO_WARNINGS",
        "YAML_CPP_STATIC_DEFINE"
    }
    
    includedirs
    {
        "%{prj.name}/src",
        "%{prj.name}/vendor/spdlog/include",
        "%{IncludeDir.GLFW}",
        "%{IncludeDir.Glad}",
        "%{IncludeDir.ImGui}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.stb_image}",
        "%{IncludeDir.entt}",
        "%{IncludeDir.yaml_cpp}"
    }

    links
    {
        "GLFW",
        "Glad",
        "ImGui",
        "yaml-cpp",
        "opengl32",
        "gdi32",
        "user32",
        "kernel32"
    }

    filter "system:windows"
        systemversion "latest"

        defines
        {
            --"MAPPER_PLATFORM_WINDOWS",
            --"MAPPER_BUILD_DLL",
            "MAPPER_FMT_DEFINE"--,
            --"GLFW_INCLUDE_NONE"
        }

    filter "configurations:Debug"
        defines "MAPPER_DEBUG"
        runtime "Debug"
        symbols "on"

    filter "configurations:Release"
        defines "MAPPER_RELEASE"
        runtime "Release"
        optimize "on"
    
    filter "configurations:Dist"
        defines "MAPPER_DIST"
        runtime "Release"
        optimize "on"


project "App"
    location "App"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"
    staticruntime "on"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    --files
    --{
    --    "%{prj.name}/src/**.h",
    --    "%{prj.name}/src/**.cpp",
	--	"%{prj.name}/vendor/glm/glm/**.hpp",
	--	"%{prj.name}/vendor/glm/glm/**.inl"
    --}
    files
    {
        "%{prj.name}/src/**.cpp",
        "%{prj.name}/src/**.h"
    }

    includedirs
    {
        "MapperEngine/vendor/spdlog/include",
        "MapperEngine/src",
        "MapperEngine/vendor",
        "%{IncludeDir.glm}",
        "%{IncludeDir.entt}",
        "%{IncludeDir.yaml_cpp}"
    }

    links
    {
        "MapperEngine",
        "GLFW",
        "Glad",
        "ImGui",
        "yaml-cpp",
        "comdlg32",
        "opengl32",
        "gdi32",
        "user32",
        "kernel32"
    }

    filter { "system:windows", "action:gmake" }
        linkoptions { "-mconsole" }
        systemversion "latest"

        defines
        {
        }

    filter "system:windows"
        systemversion "latest"

        defines
        {
        }

        postbuildcommands
        {
            'cp -r "%{wks.location}/App/assets" "%{wks.location}/bin/' .. outputdir .. '/App/"'
        }

    filter "configurations:Debug"
        defines "MAPPER_DEBUG"
        runtime "Debug"
        symbols "on"

    filter "configurations:Release"
        defines "MAPPER_RELEASE"
        runtime "Release"
        optimize "on"
    
    filter "configurations:Dist"
        defines "MAPPER_DIST"
        runtime "Release"
        optimize "on"

project "Mapping"
    location "Mapping"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"
    staticruntime "on"

    targetdir ("bin/" .. outputdir .. "/%{prj.name}")
    objdir ("bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
        "%{prj.name}/src/**.cpp",
        "%{prj.name}/src/**.h"
    }

    includedirs
    {
        "MapperEngine/vendor/spdlog/include",
        "MapperEngine/src",
        "MapperEngine/vendor",
        "%{IncludeDir.glm}",
        "%{IncludeDir.entt}",
        "%{IncludeDir.yaml_cpp}"
    }

    links
    {
        "MapperEngine",
        "GLFW",
        "Glad",
        "ImGui",
        "yaml-cpp",
        "comdlg32",
        "opengl32",
        "gdi32",
        "user32",
        "kernel32"
    }

    filter { "system:windows", "action:gmake" }
        linkoptions { "-mconsole" }
        systemversion "latest"

        defines
        {
        }

    filter "system:windows"
        systemversion "latest"

        defines
        {
        }

        postbuildcommands
        {
            'cp -r "%{wks.location}/Mapping/assets" "%{wks.location}/bin/' .. outputdir .. '/Mapping/"'
        }

    filter "configurations:Debug"
        defines "MAPPER_DEBUG"
        runtime "Debug"
        symbols "on"

    filter "configurations:Release"
        defines "MAPPER_RELEASE"
        runtime "Release"
        optimize "on"
    
    filter "configurations:Dist"
        defines "MAPPER_DIST"
        runtime "Release"
        optimize "on"
