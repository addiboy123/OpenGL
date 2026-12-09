cmake_minimum_required(VERSION 3.20)

project(OpenGL LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(glfw3 REQUIRED)
find_package(glad CONFIG REQUIRED)

#  Below is how to link the libraries to your executable manually one by one
# add_executable(opengl_app
#     src/main.cpp
# )

# target_link_libraries(opengl_app PRIVATE glfw glad::glad)

# Since we want separate executable for each file in src/, we us  a for loop


# GLM
# glm is header only library and hence doesn't trequire any compilation
add_library(glm INTERFACE)

target_include_directories(glm
    INTERFACE
        ${PROJECT_SOURCE_DIR}/vendor/glm
)

# stb_image
add_library(stb_image STATIC
    vendor/stb_image/stb_image.cpp
)

target_include_directories(stb_image
    PUBLIC
        ${PROJECT_SOURCE_DIR}/vendor/stb_image
)

# imgui
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/vendor/imgui/*.cpp"
)
add_library(imgui ${SOURCES})

target_include_directories(imgui
    PUBLIC
        ${PROJECT_SOURCE_DIR}/vendor/imgui
)
target_link_libraries(imgui PUBLIC glfw)

# Project files
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/library/src/*.cpp"
)

add_library(opengl_tutorial ${SOURCES})
target_include_directories(opengl_tutorial PUBLIC ${PROJECT_SOURCE_DIR}/library/include)
target_link_libraries(opengl_tutorial PUBLIC imgui glm stb_image glfw glad::glad)

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")

foreach(SOURCE ${SOURCES})

    get_filename_component(EXECUTABLE_NAME ${SOURCE} NAME_WE)

    add_executable(${EXECUTABLE_NAME} ${SOURCE})
    target_link_libraries(${EXECUTABLE_NAME}
        PRIVATE glfw glad::glad
    )

endforeach()


file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src_part_2/*.cpp")

foreach(SOURCE ${SOURCES})

    get_filename_component(EXECUTABLE_NAME ${SOURCE} NAME_WE)

    add_executable(${EXECUTABLE_NAME} ${SOURCE})
    target_link_libraries(${EXECUTABLE_NAME}
        PRIVATE  opengl_tutorial
    )

endforeach()