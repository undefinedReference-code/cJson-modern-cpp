cmake_minimum_required(VERSION 3.16)

project(cjson-modern VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_options(/W4 /permissive-)
else()
    add_compile_options(-Wall -Wextra -Wpedantic -Wconversion)
endif()

set(HEADER_FILES
    include/Value.hpp
    include/JsonParser.hpp
    External/fast_float/fast_float.h
)

set(SRC_FILES
    src/Value.cpp
    src/JsonParser.cpp
)


add_library(cjson_lib STATIC
    ${SRC_FILES}
    ${HEADER_FILES}
)

target_include_directories(cjson_lib PUBLIC 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/External>
    $<INSTALL_INTERFACE:include>
)

enable_testing()

include(FetchContent)
message(STATUS "Fetching GoogleTest...")
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE
)

set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

add_subdirectory(tests)