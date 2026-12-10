# Project files library
file(GLOB SOURCES CONFIGURE_DEPENDS
    "${PROJECT_SOURCE_DIR}/tests/src/*.cpp"
)

add_library(tests ${SOURCES})
target_include_directories(tests PUBLIC ${PROJECT_SOURCE_DIR}/tests/include)
target_link_libraries(tests PRIVATE opengl_tutorial imgui glad::glad)
# target_link_libraries(tests PUBLIC imgui glm stb_image glfw glad::glad)