project "Mapping"
    location "Mapping"
    kind "ConsoleApp"
    language "C++"
    cppdialect "C++20"
    staticruntime "on"

    targetdir ("%{wks.location}/bin/" .. outputdir .. "/%{prj.name}")
    objdir ("%{wks.location}/bin-int/" .. outputdir .. "/%{prj.name}")

    files
    {
        "src/**.cpp",
        "src/**.h"
    }

    includedirs
    {
        "%{wks.location}/MapperEngine/vendor/spdlog/include",
        "%{wks.location}/MapperEngine/src",
        "%{wks.location}/MapperEngine/vendor",
        "%{IncludeDir.glm}",
        "%{IncludeDir.entt}",
        "%{IncludeDir.yaml_cpp}",
        "%{IncludeDir.ImGuizmo}"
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
