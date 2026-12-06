// This Source Code Form is subject to the terms of the Mozilla Public
// License, v. 2.0. If a copy of the MPL was not distributed with this
// file, You can obtain one at https://mozilla.org/MPL/2.0/.

#pragma once

#ifdef BUILD_LOOM_RUNTIME_ASL_WINDOWS
#define LOOM_RUNTIME_ASL_WINDOWS_ABI __declspec(dllexport)
#else
#define LOOM_RUNTIME_ASL_WINDOWS_ABI __declspec(dllimport)
#endif