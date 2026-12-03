#pragma once

#include "IUnknown.hpp"

namespace Loom
{
  namespace Interface
  {
    class IApplication : public IUnknown
    {
    public:
      enum class EFileOpenMode : UINT8
      {
        Read = 0,
        Write = 1,
        ReadWrite = 2,
      };

      using ThreadFunc = void (*)(LPVOID);

      virtual IUnknown* GetInterface(IUnknown::InterfaceID ID) = 0;
      virtual IUnknown* OpenFile(LPCCHAR FilePath, EFileOpenMode OpenMode) = 0;
      virtual IUnknown* GetConsoleDescriptors() = 0;
      virtual IUnknown* CreateConsole(IUnknown* ConsolePipe) = 0;
      virtual IUnknown* CreateMutex() = 0;
      virtual IUnknown* CreateThread(ThreadFunc Function, LPVOID Arg) = 0;
    };
  } // namespace Interface
} // namespace Loom