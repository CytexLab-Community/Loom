// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "IUnknown.hpp"

namespace Loom
{
  namespace Interface
  {
    class IMovable
    {
    public:
      static InterfaceID QueryInterfaceID()
      {
        return {(UINT64)0xc3a7a480717bc92c, // CytexLab
                (UINT64)0x33d0fa882c35523c, // Loom
                (UINT64)0x4f87ac8574f59835, // Specification.RunTime.Movable
                1};
      }

      virtual void Move(IMovable* Source) = 0;
    };
  } // namespace Interface
} // namespace Loom