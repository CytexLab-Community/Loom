// Copyright (c) 2026, CytexLab Community

#pragma once

#ifdef BUILD_CYTELAB_LOOM_CORE
#define ABI_CYTEXLAB_LOOM_CORE __declspec(dllexport)
#else
#define ABI_CYTEXLAB_LOOM_CORE __declspce(dllimport)
#endif