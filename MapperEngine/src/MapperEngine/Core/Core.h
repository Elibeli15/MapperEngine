#pragma once

#include "MapperEngine/Core/PlatformDetection.h"

#include <memory>

#ifdef MAPPER_DEBUG
    #if defined(MAPPER_PLATFORM_WINDOWS)
		#define MAPPER_DEBUGBREAK() __debugbreak()
	#elif defined(MAPPER_PLATFORM_LINUX)
		#include <signal.h>
		#define MAPPER_DEBUGBREAK() raise(SIGTRAP)
	#else
		#error "Platform doesn't support debugbreak yet!"
	#endif
    #define MAPPER_ENABLE_ASSERTS
#else
	#define MAPPER_DEBUGBREAK()
#endif

#define MAPPER_EXPAND_MACRO(x) x
#define MAPPER_STRINGIFY_MACRO(x) #x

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

#include "MapperEngine/Core/Log.h"
#include "MapperEngine/Core/Assert.h"