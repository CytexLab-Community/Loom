// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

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