#pragma once

#include "IUnknown.hpp"
#include "types.hpp"

namespace Loom
{
  namespace Interface
  {
    class IBootstrapFooter
    {
    public:
      virtual void PushObject(InterfaceID Interface, IUnknown* Object) = 0;
      virtual BOOL IsFull() = 0;
      virtual BOOL IsPushed(InterfaceID Interface) = 0;
    };

    class IBootstrap
    {
    public:
      virtual void OnCreate() = 0;
      virtual void OnLoad() = 0;
      virtual void OnInit(IBootstrapFooter* Footer) = 0;
      virtual void OnShutdown() = 0;
      virtual void OnUnload() = 0;
      virtual void OnCleanup() = 0;
    };
  } // namespace Interface
} // namespace Loom