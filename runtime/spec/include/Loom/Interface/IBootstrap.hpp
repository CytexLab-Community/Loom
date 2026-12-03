#pragma once

#include "IMovable.hpp"
#include "IUnknown.hpp"

namespace Loom
{
  namespace Interface
  {
    class IBootstrapState : public IUnknown
    {
    public:
      virtual void Push(IUnknown::InterfaceID ID, IMovable* Interface) = 0;
    };

    class IBootstrap : public IUnknown
    {
    public:
      virtual void OnCreate() = 0;
      virtual void OnLoad() = 0;
      virtual void OnInit(IBootstrapState* State) = 0;
      virtual void OnShutdown() = 0;
      virtual void OnUnload() = 0;
      virtual void OnCleanup() = 0;
    };
  } // namespace Interface
} // namespace Loom