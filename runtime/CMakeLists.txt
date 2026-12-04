# This Source Code Form is subject to the terms of the Mozilla Public
# License, v. 2.0. If a copy of the MPL was not distributed with this
# file, You can obtain one at https://mozilla.org/MPL/2.0/.

add_library(Loom.RunTime.Specification INTERFACE)
target_include_directories(Loom.RunTime.Specification INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/spec/include)
target_link_libraries(Loom.RunTime.Specification INTERFACE Loom.Meta)