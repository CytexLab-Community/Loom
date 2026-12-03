#pragma once

#ifdef BUILD_LOOM_CORE
#define LOOM_CORE_ABI __declspec(dllexport)
#else
#define LOOM_CORE_ABI __declspec(dllimport)
#endif