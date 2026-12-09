# GLM
# glm is header only library and hence doesn't trequire any compilation
add_library(glm INTERFACE)

target_include_directories(glm
    INTERFACE
        ${PROJECT_SOURCE_DIR}/vendor/glm
)

# stb_image
add_library(stb_image STATIC
    ${PROJECT_SOURCE_DIR}/vendor/stb_image/stb_image.cpp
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