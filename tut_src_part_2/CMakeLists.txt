# Project files tut_src_part_2

file(GLOB SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/tut_src_part_2/*.cpp")

foreach(SOURCE ${SOURCES})

    get_filename_component(EXECUTABLE_NAME ${SOURCE} NAME_WE)

    add_executable(${EXECUTABLE_NAME} ${SOURCE})
    target_link_libraries(${EXECUTABLE_NAME}
        PRIVATE  opengl_tutorial tests
    )

endforeach()