# Copyright(c) 2019 spdlog authors Distributed under the MIT License (http://opensource.org/licenses/MIT)

cmake_minimum_required(VERSION 3.11)
project(spdlog_examples CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(NOT TARGET spdlog)
    # Stand-alone build
    find_package(spdlog REQUIRED)
endif()

# ---------------------------------------------------------------------------------------
# Example of using pre-compiled library
# ---------------------------------------------------------------------------------------
add_executable(example example.cpp)
target_link_libraries(example PRIVATE spdlog::spdlog $<$<BOOL:${MINGW}>:ws2_32>)

# ---------------------------------------------------------------------------------------
# Qt6 QString example
# ---------------------------------------------------------------------------------------
find_package(Qt6 QUIET COMPONENTS Core)

if(Qt6_FOUND)
    message(STATUS "Qt6 found, building qt_example")
    add_executable(qt_example qt_example.cpp)
    target_link_libraries(qt_example PRIVATE spdlog::spdlog Qt6::Core $<$<BOOL:${MINGW}>:ws2_32>)
    target_compile_features(qt_example PRIVATE cxx_std_20)
else()
    message(STATUS "Qt6 not found, skipping qt_example")
endif()
