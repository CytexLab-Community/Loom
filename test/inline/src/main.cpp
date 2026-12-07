#include "ASL.Win32.Allocator.hpp"
#include "types.hpp"

extern "C"
{
  __declspec(dllimport) void ExitProcess(DWORD);
}

void main(Loom::Interface::IUnknown* allocator)
{
  Loom::Interface::IAllocator* obj =
      (Loom::Interface::IAllocator*)allocator->QueryInterface(Loom::Interface::IAllocator::QueryInterfaceID());

  Loom::Interface::MAllocatorHandle handle;
  Loom::Interface::MAllocatorResult res = obj->Allocate(handle, 4096);
}

extern "C" void __loom_runtime_entry(void)
{
  RunTime_ASL_Allocator_Win32 impl;

  Loom::Interface::MAllocatorResult res = impl.Init(4096, sizeof(RunTime_ASL_Allocator_Win32_Item) * 100);

  main((Loom::Interface::IUnknown*)&impl);

  res = impl.DeInit();

  ExitProcess(0);
}