# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

find_program(LOOM_CLANG_EXECUTABLE NAMES clang)
find_program(LOOM_CLANGXX_EXECUTABLE NAMES clang++)
find_program(LOOM_LLVMLIB_EXECUTABLE NAMES llvm-lib)
find_program(LOOM_LLDLINK_EXECUTABLE NAMES lld-link)

if(NOT LOOM_CLANG_EXECUTABLE)
  message(FATAL_ERROR "clang not found in PATH. Please install LLVM or add it to PATH.")
endif()
if(NOT LOOM_CLANGXX_EXECUTABLE)
  message(FATAL_ERROR "clang++ not found in PATH. Please install LLVM or add it to PATH.")
endif()
if (NOT LOOM_LLVMLIB_EXECUTABLE)
  message(FATAL_ERROR "llvm-lib not found in PATH. Please install LLVM or add it to PATH.")
endif()
if (NOT LOOM_LLDLINK_EXECUTABLE)
  message(FATAL_ERROR "lld-link not found in PATH. Please install LLVM or add it to PATH.")
endif()

set(CMAKE_C_COMPILER "${LOOM_CLANG_EXECUTABLE}")
set(CMAKE_CXX_COMPILER "${LOOM_CLANGXX_EXECUTABLE}")
set(CMAKE_ASM_COMPILER "${LOOM_CLANG_EXECUTABLE}")
set(CMAKE_AR "${LOOM_LLVMLIB_EXECUTABLE}")
set(CMAKE_LINKER "${LOOM_LLDLINK_EXECUTABLE}")

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_LIST_DIR}")
set(CMAKE_SYSTEM_NAME LoomWindows)

if (NOT CMAKE_BUILD_TYPE)
set(CMAKE_BUILD_TYPE "Debug")
endif()