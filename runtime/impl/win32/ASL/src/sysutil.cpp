// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#include "sysutil.hpp"

BOOL CompareInterfaceID(Loom::Interface::InterfaceID Id1, Loom::Interface::InterfaceID Id2)
{
  if (Id1.DeveloperHash == Id2.DeveloperHash and Id1.ProjectHash == Id2.ProjectHash and
      Id1.ComponentHash == Id2.ComponentHash and Id1.InterfaceVersion == Id2.InterfaceVersion)
    return true;
  return false;
}