#pragma once

#include "types.hpp"

namespace Loom
{
  namespace Interface
  {
    class IMovable
    {
    public:
      virtual BOOL IsAvailableMove() = 0;
      virtual void Move(IMovable* Source) = 0;
    };
  } // namespace Interface
} // namespace Loom