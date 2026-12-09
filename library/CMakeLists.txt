# Project files library
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/library/src/*.cpp"
)

add_library(opengl_tutorial ${SOURCES})
target_include_directories(opengl_tutorial PUBLIC ${PROJECT_SOURCE_DIR}/library/include/opengl_tutorial)
target_link_libraries(opengl_tutorial PUBLIC imgui glm stb_image glfw glad::glad)