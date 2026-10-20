workspace "2D-GameEngine"
    architecture "x64"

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
IncludeDir["glm"] = "MapperEngine/vendor/glm"
IncludeDir["Glad"] = "MapperEngine/vendor/glad/include"
IncludeDir["ImGui"] = "MapperEngine/vendor/imgui"

group "Dependencies"
        include "MapperEngine/vendor/GLFW"
        include "MapperEngine/vendor/glad"
        include "MapperEngine/vendor/imgui"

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
        "_CRT_SECURE_NO_WARNINGS"
    }
    
    includedirs
    {
        "%{prj.name}/src",
        "%{prj.name}/vendor/spdlog/include",
        "%{prj.name}/vendor/stb_image",
        "%{IncludeDir.GLFW}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.Glad}",
        "%{IncludeDir.ImGui}"
    }

    links
    {
        "GLFW",
        "Glad",
        "ImGui",
        "opengl32",
        "gdi32",
        "user32",
        "kernel32"
    }

    filter "system:windows"
        systemversion "latest"

        defines
        {
            "MAPPER_PLATFORM_WINDOWS",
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
        "%{prj.name}/src/Main.cpp",
    }

    includedirs
    {
        "MapperEngine/vendor/spdlog/include",
        "MapperEngine/src",
        "MapperEngine/vendor",
        "%{IncludeDir.GLFW}",
        "%{IncludeDir.glm}",
        "%{IncludeDir.Glad}",
        "%{IncludeDir.ImGui}"
    }

    links
    {
        "MapperEngine",
        "GLFW",
        "Glad",
        "ImGui",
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
            "MAPPER_PLATFORM_WINDOWS"
        }

    filter "system:windows"
        systemversion "latest"

        defines
        {
            "MAPPER_PLATFORM_WINDOWS"
        }

        --postbuildcommands
        --{
        --    'cp -rn "%{wks.location}/App/Shaders" "%{wks.location}/bin/' .. outputdir .. '/App/"',
        --    'cp -rn "%{wks.location}/App/Textures" "%{wks.location}/bin/' .. outputdir .. '/App/"'
        --}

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
