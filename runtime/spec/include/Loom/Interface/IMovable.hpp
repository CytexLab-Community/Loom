#pragma once

#include "IUnknown.hpp"

namespace Loom
{
  namespace Interface
  {
    class IMovable : public virtual IUnknown
    {
    public:
      virtual void Move(IMovable* From) = 0;
    };
  } // namespace Interface
} // namespace Loom