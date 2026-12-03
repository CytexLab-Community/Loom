#include "test.hpp"
#include "types.hpp"

extern "C" void __loom_runtime_entry()
{
  InitTests();
  UINT64 count = GetTestsCount();
}