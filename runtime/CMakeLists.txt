add_library(Loom.RunTime.Specification INTERFACE)
target_include_directories(Loom.RunTime.Specification INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/spec/include)
target_link_libraries(Loom.RunTime.Specification INTERFACE Loom.Meta)