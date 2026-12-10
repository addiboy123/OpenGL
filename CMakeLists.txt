cmake_minimum_required(VERSION 3.20)

project(OpenGL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(glfw3 REQUIRED)
find_package(glad CONFIG REQUIRED)


add_subdirectory(vendor)
add_subdirectory(library)
add_subdirectory(tests)

add_subdirectory(tut_src)
add_subdirectory(tut_src_part_2)
