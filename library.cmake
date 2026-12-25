#
# LIB_PREFIX: TINY_CALC
#
# This file provides the tiny_calc static library for a parent project.
# Include it from the parent CMakeLists.txt, or add this directory with
# add_subdirectory(). Then link the library with:
#
#   target_link_libraries(<target> PRIVATE tiny_calc)
#
# Before including this file, the parent project can set:
#
# TINY_CALC_OPTS_FILE: path to the user options file. If it is not set,
#                      the default template is used.
# TINY_CALC_COMPILE_OPTIONS: extra compiler options for the library.
# TINY_CALC_COMPILE_DEFINITIONS: extra compile definitions for the library.
#

set(TINY_CALC_CUSTOM_INC_DIR ${CMAKE_CURRENT_BINARY_DIR}/lib_inc)

set(tiny_calc_SRCS
    ${CMAKE_CURRENT_LIST_DIR}/parser.c
    ${CMAKE_CURRENT_LIST_DIR}/lexer.c
    ${CMAKE_CURRENT_LIST_DIR}/token.c
    ${CMAKE_CURRENT_LIST_DIR}/eval.c
    ${CMAKE_CURRENT_LIST_DIR}/utils.c
)

set(tiny_calc_include_DIRS
    ${TINY_CALC_CUSTOM_INC_DIR}
    ${CMAKE_CURRENT_LIST_DIR}
)

if(NOT TARGET tiny_calc)
    add_library(tiny_calc STATIC ${tiny_calc_SRCS})
    target_include_directories(tiny_calc PUBLIC ${tiny_calc_include_DIRS})
    target_compile_options(tiny_calc PRIVATE ${TINY_CALC_COMPILE_OPTIONS})
    target_compile_definitions(tiny_calc PRIVATE ${TINY_CALC_COMPILE_DEFINITIONS})
    target_link_libraries(tiny_calc PUBLIC m)
    set_target_properties(tiny_calc PROPERTIES
        PREFIX ""
        OUTPUT_NAME "tiny_calc"
        ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}"
    )
endif()

if(NOT TINY_CALC_OPTS_FILE)
    message(STATUS "Using default tiny_calc_opts.h file")
    set(TINY_CALC_OPTS_FILE ${CMAKE_CURRENT_LIST_DIR}/tiny_calc_opts_template.h)
else()
    message(STATUS "Using custom tiny_calc_opts.h file from ${TINY_CALC_OPTS_FILE}")
endif()

configure_file(${TINY_CALC_OPTS_FILE} ${TINY_CALC_CUSTOM_INC_DIR}/tiny_calc_opts.h COPYONLY)
