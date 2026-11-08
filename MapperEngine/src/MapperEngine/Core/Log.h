#pragma once

#include "MapperEngine/Core/Core.h"
#include "spdlog/spdlog.h"
#include "spdlog/fmt/ostr.h"
#include "spdlog/sinks/stdout_color_sinks.h"

namespace MapperEngine
{

    class Log
    {
    public:
        static void Init();

        inline static std::shared_ptr<spdlog::logger>& GetMapperEngineLogger() { return s_MapperEngineLogger; }
        inline static std::shared_ptr<spdlog::logger>& GetClientLogger() { return s_ClientLogger; }
    private:
        static std::shared_ptr<spdlog::logger> s_MapperEngineLogger;
        static std::shared_ptr<spdlog::logger> s_ClientLogger;
    };
    
}

//MapperEngine log macros
#define MAPPER_CORE_TRACE(...)        ::MapperEngine::Log::GetMapperEngineLogger()->trace(__VA_ARGS__)
#define MAPPER_CORE_INFO(...)         ::MapperEngine::Log::GetMapperEngineLogger()->info(__VA_ARGS__)
#define MAPPER_CORE_WARN(...)         ::MapperEngine::Log::GetMapperEngineLogger()->warn(__VA_ARGS__)
#define MAPPER_CORE_ERROR(...)        ::MapperEngine::Log::GetMapperEngineLogger()->error(__VA_ARGS__)
#define MAPPER_CORE_CRITICAL(...)     ::MapperEngine::Log::GetMapperEngineLogger()->critical(__VA_ARGS__)

//Client log macros
#define MAPPER_TRACE(...)             ::MapperEngine::Log::GetClientLogger()->trace(__VA_ARGS__)
#define MAPPER_INFO(...)              ::MapperEngine::Log::GetClientLogger()->info(__VA_ARGS__)
#define MAPPER_WARN(...)              ::MapperEngine::Log::GetClientLogger()->warn(__VA_ARGS__)
#define MAPPER_ERROR(...)             ::MapperEngine::Log::GetClientLogger()->error(__VA_ARGS__)
#define MAPPER_CRITICAL(...)          ::MapperEngine::Log::GetClientLogger()->critical(__VA_ARGS__)
