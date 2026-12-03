add_library(Loom.Core SHARED)
file(GLOB_RECURSE Loom.Core_src CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.s"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.hpp"
)
target_link_libraries(Loom.Core PUBLIC Loom.Meta)
target_sources(Loom.Core PRIVATE ${Loom.Core_src})
target_include_directories(Loom.Core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include")
target_compile_definitions(Loom.Core PRIVATE BUILD_LOOM_CORE LOOM_MODULE="Core")

if (${CMAKE_SYSTEM_NAME} STREQUAL "LoomWindows")
target_link_libraries(Loom.Core PUBLIC Loom.LibBase.Windows)
target_include_directories(Loom.Core PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/win32/include")
endif()