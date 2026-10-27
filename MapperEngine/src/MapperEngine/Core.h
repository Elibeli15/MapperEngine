#pragma once

#include <memory>

#ifdef MAPPER_PLATFORM_WINDOWS
//#if MAPPER_DYNAMIC_LINK
//    #ifdef MAPPER_BUILD_DLL
//        #define MAPPER_API __declspec(dllexport)
//    #else
//        #define MAPPER_API __declspec(dllimport)
//    #endif
//#else
//    #define MAPPER_API
//#endif
#else
    #error MapperEngine only supports Windows!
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

#define MAPPER_BIND_EVENT_FN(fn) std::bind(&fn, this, std::placeholders::_1)

namespace MapperEngine
{
    template<typename T>
    using Scope = std::unique_ptr<T>;
    
    template<typename T>
    using Ref = std::shared_ptr<T>;
}