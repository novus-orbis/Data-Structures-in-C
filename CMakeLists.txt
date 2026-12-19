cmake_minimum_required(VERSION 3.15)
project(DataStructuresInC LANGUAGES C)

add_library(DataStructuresInC INTERFACE
    include/data_structure_error.h
    include/deque.h
    include/dynamic_array.h
    include/hash_table.h
    include/linked_list.h
)

target_compile_features(DataStructuresInC INTERFACE c_std_99)
set_target_properties(DataStructuresInC PROPERTIES C_EXTENSIONS OFF)

target_include_directories(DataStructuresInC INTERFACE
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)