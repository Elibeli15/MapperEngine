#pragma once

#include "MapperEngine/Core/PlatformDetection.h"

#ifdef MAPPER_PLATFORM_WINDOWS
	#ifndef NOMINMAX
		// See github.com/skypjack/entt/wiki/Frequently-Asked-Questions#warning-c4003-the-min-the-max-and-the-macro
		#define NOMINMAX
	#endif
#endif

#include <iostream>
#include <memory>
#include <utility>
#include <algorithm>
#include <functional>
#include <chrono>

/*
#include <stdexcept>
#include <set>
#include <format>
#include <filesystem>
#include <type_traits>
#include <assert.h>
#include <ranges>
*/

#include <string>
#include <sstream>
#include <array>
#include <fstream>
#include <vector>
#include <unordered_map>
#include <unordered_set>

#include "MapperEngine/Core/Core.h"

#include "MapperEngine/Core/Log.h"

#include "MapperEngine/Debug/Instrumentor.h"

#ifdef MAPPER_PLATFORM_WINDOWS
    #include <windows.h>
#endif

