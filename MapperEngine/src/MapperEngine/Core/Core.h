#pragma once

#include <memory>

#include "MapperEngine/Core/Log.h"

#ifdef _WIN32
    #ifdef _WIN64
        #define MAPPER_PLATFORM_WINDOWS
    #else
        #error "x86 Builds are not supported!"
    #endif
#elif defined(__APPLE__) || defined(__MACH__)
    #include <TargetConditionals.h>
    #if TARGET_IPHONE_SIMULATOR == 1
        #error "IOS simulator is not supported!"
    #elif TARGET_OS_IPHONE == 1
        #define MAPPER_PLATFORM_IOS
        #error "IOS is not supported!"
    #elif TARGET_OS_MAC == 1
        #define MAPPER_PLATFORM_MACOS
        #error "MacOS is not supported!"
    #else
        #error "Unknown Apple platform!"
    #endif
#elif defined(__ANDROID__)
    #define MAPPER_PLATFORM_ANDROID
    #error "Android is not supported!"
#elif defined(__linux__)
    #define MAPPER_PLATFORM_LINUX
    #error "Linux is not supported!"
#else
    #error "Unknown Platform!"
#endif

#ifdef MAPPER_DEBUG
    #define MAPPER_ENABLE_ASSERTS
#endif

#ifdef MAPPER_ENABLE_ASSERTS
    #define MAPPER_ASSERT(x, ...) { if(!(x)) { MAPPER_ERROR("Assertion Failed: {0}", __VA_ARGS__); __debugbreak(); } }
    #define MAPPER_CORE_ASSERT(x, ...) { if(!(x)) { MAPPER_CORE_ERROR("Assertion Failed: {0}", __VA_ARGS__); __debugbreak(); } }
#else
    #define MAPPER_ASSERT(x, ...)
    #define MAPPER_CORE_ASSERT(x, ...)
#endif

#define BIT(x) (1 << x)

#define MAPPER_BIND_EVENT_FN(fn) [this](auto&&... args) -> decltype(auto) { return this->fn(std::forward<decltype(args)>(args)...); }

namespace MapperEngine
{
    template<typename T>
    using Scope = std::unique_ptr<T>;
    template<typename T, typename ... Args>
    constexpr Scope<T> CreateScope(Args&& ... args)
    {
        return std::make_unique<T>(std::forward<Args>(args)...);
    }
    
    template<typename T>
    using Ref = std::shared_ptr<T>;
    template<typename T, typename ... Args>
    constexpr Ref<T> CreateRef(Args&& ... args)
    {
        return std::make_shared<T>(std::forward<Args>(args)...);
    }
}