cmake_minimum_required(VERSION 3.25)

project(PX4-LogReader VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 6.12 COMPONENTS Core Quick Graphs REQUIRED)

qt_standard_project_setup(REQUIRES 6.12)

add_subdirectory(external/ulog_cpp)
add_subdirectory(lib)
add_subdirectory(LogReader)

