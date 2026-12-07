# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

cmake_minimum_required(VERSION 3.20)

project(LoomSDK VERSION 1.0.0 LANGUAGES ASM CXX)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out/dist/${CMAKE_BUILD_TYPE}/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out/lib/${CMAKE_BUILD_TYPE}/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out/lib/${CMAKE_BUILD_TYPE}/")

add_library(Loom.Meta INTERFACE)
target_include_directories(Loom.Meta INTERFACE "${CMAKE_CURRENT_SOURCE_DIR}/meta/include")

if (${CMAKE_SYSTEM_NAME} STREQUAL "LoomWindows")
add_library(Loom.LibBase.Windows STATIC)
file(GLOB_RECURSE Loom.LibBase_src CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/libbase/src/*.s"
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/libbase/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/lib/libbase/src/*.hpp"
)
target_sources(Loom.LibBase.Windows PRIVATE ${Loom.LibBase_src})
target_include_directories(Loom.LibBase.Windows PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/lib/libbase/include")
target_link_libraries(Loom.LibBase.Windows PUBLIC Loom.Meta)
target_compile_definitions(Loom.LibBase.Windows PRIVATE "BUILD_LOOM_LIBBASE")
endif()

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/core)

add_subdirectory(${CMAKE_CURRENT_SOURCE_DIR}/runtime)

add_executable(Loom.Test.Inline)
file(GLOB_RECURSE Loom.Test.Inline_src CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/test/inline/src/*.s"
    "${CMAKE_CURRENT_SOURCE_DIR}/test/inline/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/test/inline/src/*.hpp"
)
target_sources(Loom.Test.Inline PRIVATE ${Loom.Test.Inline_src})
target_link_libraries(Loom.Test.Inline Loom.RunTime.ASL.Windows Loom.Core Loom.Meta)
target_link_libraries(Loom.Test.Inline "${CMAKE_CURRENT_SOURCE_DIR}/runtime/impl/win32/libs/kernel32.lib")