# Copyright (c) 2026, CytexLab Community

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out/dist/${CMAKE_SYSTEM_NAME}/${CMAKE_BUILD_TYPE}/")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out/dist/${CMAKE_SYSTEM_NAME}/${CMAKE_BUILD_TYPE}/")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/out/lib/${CMAKE_SYSTEM_NAME}/${CMAKE_BUILD_TYPE}/")

cmake_minimum_required(VERSION 3.20)
project(Loom LANGUAGES CXX)

# Мета библиотека
add_library(Loom.Meta INTERFACE)
target_include_directories(Loom.Meta INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/libs/meta/inc)

# Дополнительные библиотеки для конкретной платформы
if (${CMAKE_SYSTEM_NAME} STREQUAL "LWin")
add_library(Loom.WinLib STATIC)
target_sources(Loom.WinLib PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/libs/winlib/src/WinLib.cpp)
target_include_directories(Loom.WinLib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/libs/winlib/inc)
target_link_libraries(Loom.WinLib PUBLIC Loom.Meta)
target_compile_definitions(Loom.WinLib PRIVATE BUILD_CYTEXLAB_LOOM_WINLIB)
endif()

# Ядро
add_library(Loom.Core SHARED)
target_sources(Loom.Core PRIVATE 
${CMAKE_CURRENT_SOURCE_DIR}/core/src/stack.cpp
)
target_include_directories(Loom.Core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/core/inc)
target_link_libraries(Loom.Core PUBLIC Loom.Meta)
target_compile_definitions(Loom.Core PRIVATE BUILD_CYTELAB_LOOM_CORE CYTEXLAB_LOOM_MODULE="CytexLab.Loom.Core" CYTEXLAB_LOOM_CORE_STACK_SIZE=150)
if (${CMAKE_SYSTEM_NAME} STREQUAL "LWin")
target_link_libraries(Loom.Core PRIVATE Loom.WinLib)
target_include_directories(Loom.Core PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/core/win/inc)
endif()

# Загрузчик RunTime

# Реализация ASL для RunTime

# Библиотеки