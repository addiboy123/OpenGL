# Project files tut_src
file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/tut_src/*.cpp")

foreach(SOURCE ${SOURCES})

    get_filename_component(EXECUTABLE_NAME ${SOURCE} NAME_WE)

    add_executable(${EXECUTABLE_NAME} ${SOURCE})
    target_link_libraries(${EXECUTABLE_NAME}
        PRIVATE glfw glad::glad
    )

endforeach()