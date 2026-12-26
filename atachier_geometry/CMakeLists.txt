cmake_minimum_required(VERSION 3.20)

project(atachier_geometry LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(atachier_geometry SHARED
    src/box.cpp
    src/batch.cpp
    src/c_api.cpp
    src/avx2.cpp
)

target_compile_definitions(atachier_geometry
    PRIVATE ATACHIER_GEOMETRY_EXPORTS
)

target_include_directories(atachier_geometry
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

option(ATACHIER_TESTING "Enable test-only scalar override" OFF)

if(ATACHIER_TESTING)
    target_compile_definitions(
        atachier_geometry PRIVATE ATACHIER_TESTING
    )
endif()
