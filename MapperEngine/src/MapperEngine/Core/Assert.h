#pragma once

#include "MapperEngine/Core/Core.h"
#include "MapperEngine/Core/Log.h"
#include <filesystem>

#ifdef MAPPER_ENABLE_ASSERTS

	// Alteratively we could use the same "default" message for both "WITH_MSG" and "NO_MSG" and
	// provide support for custom formatting by concatenating the formatting string instead of having the format inside the default message
	#define MAPPER_INTERNAL_ASSERT_IMPL(error_macro, check, ...) { if(!(check)) { MAPPER_INTERNAL_ASSERT_SELECT(error_macro, check __VA_OPT__(, __VA_ARGS__)); MAPPER_DEBUGBREAK(); } }
	#define MAPPER_INTERNAL_ASSERT_WITH_MSG(error_macro, check, ...) error_macro("Assertion failed: {0}", __VA_ARGS__)
	#define MAPPER_INTERNAL_ASSERT_(error_macro, check) error_macro("Assertion '{0}' failed at {1}:{2}", MAPPER_STRINGIFY_MACRO(check), std::filesystem::path(__FILE__).filename().string(), __LINE__)
	#define MAPPER_INTERNAL_ASSERT_CAT_IMPL(a, b) a##b
	#define MAPPER_INTERNAL_ASSERT_CAT(a, b) MAPPER_INTERNAL_ASSERT_CAT_IMPL(a, b)
	#define MAPPER_INTERNAL_ASSERT_SELECT(error_macro, check, ...) MAPPER_INTERNAL_ASSERT_CAT(MAPPER_INTERNAL_ASSERT_, __VA_OPT__(WITH_MSG))(error_macro, check __VA_OPT__(, __VA_ARGS__))

	// Supports condition-only assertions and formatted messages with any number of arguments.
	#define MAPPER_ASSERT(...) MAPPER_EXPAND_MACRO( MAPPER_INTERNAL_ASSERT_IMPL(MAPPER_ERROR, __VA_ARGS__) )
	#define MAPPER_CORE_ASSERT(...) MAPPER_EXPAND_MACRO( MAPPER_INTERNAL_ASSERT_IMPL(MAPPER_CORE_ERROR, __VA_ARGS__) )
#else
	#define MAPPER_ASSERT(...)
	#define MAPPER_CORE_ASSERT(...)
#endif