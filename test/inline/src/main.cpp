#include "types.hpp"

extern "C"
{
  __declspec(dllimport) void ExitProcess(DWORD);
}

extern "C" void __loom_runtime_entry(void) { ExitProcess(0); }