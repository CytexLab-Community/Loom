# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

add_library(Loom.RunTime.Specification INTERFACE)
target_include_directories(Loom.RunTime.Specification INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/spec/include)
target_link_libraries(Loom.RunTime.Specification INTERFACE Loom.Meta)

add_library(Loom.RunTime.Loader.Windows SHARED)
target_include_directories(Loom.RunTime.Loader.Windows PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/impl/win32/loader/include)
file(GLOB_RECURSE Loom.Runtime.Loader.Windows_src CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/impl/win32/loader/src/*.s"
    "${CMAKE_CURRENT_SOURCE_DIR}/impl/win32/loader/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/impl/win32/loader/src/*.hpp"
)
target_sources(Loom.RunTime.Loader.Windows PRIVATE ${Loom.Runtime.Loader.Windows_src})
target_link_libraries(Loom.RunTime.Loader.Windows PUBLIC Loom.RunTime.Specification Loom.LibBase.Windows Loom.Meta)
target_compile_definitions(Loom.RunTime.Loader.Windows PRIVATE BUILD_LOOM_RUNTIME_LOADER_WINDOWS LOOM_MODULE="RunTime.Loader.Windows")