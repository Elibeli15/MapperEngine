#include "mppch.h"

namespace MapperEngine {

    std::shared_ptr<spdlog::logger> Log::s_MapperEngineLogger;
    std::shared_ptr<spdlog::logger> Log::s_ClientLogger;

    void Log::Init()
    {
        spdlog::set_pattern("%^[%T] %n: %v %$");
        s_MapperEngineLogger = spdlog::stdout_color_mt("Mapper");
        s_MapperEngineLogger->set_level(spdlog::level::trace);

        s_ClientLogger = spdlog::stdout_color_mt("APP");
        s_ClientLogger->set_level(spdlog::level::trace);
    }

}