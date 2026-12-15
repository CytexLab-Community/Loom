// Copyright (c) 2026, CytexLab Community

#pragma once

#include "CytexLab/Loom/Types.hpp"

extern "C"
{
  CytexLab::Loom::INT32 __loom_runtime_library_entry(CytexLab::Loom::LPVOID hinstDLL, CytexLab::Loom::DWORD fdwReason,
                                                     CytexLab::Loom::LPVOID lpvReserved);
}