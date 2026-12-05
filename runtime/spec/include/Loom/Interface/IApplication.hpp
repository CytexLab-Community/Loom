// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#include "IUnknown.hpp"
#include "types.hpp"

namespace Loom
{
  namespace Interface
  {
    class IApplication
    {
    public:
      static InterfaceID QueryInterfaceID()
      {
        return {(UINT64)0xc3a7a480717bc92c, (UINT64)0x33d0fa882c35523c, (UINT64)0xc2ee954d0b34a42c, 1};
      }

      virtual IUnknown* QueryObject(InterfaceID Interface) = 0;
    };
  } // namespace Interface
} // namespace Loom