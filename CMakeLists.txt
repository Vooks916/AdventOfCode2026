cmake_minimum_required(VERSION 3.20)
project(aoc2026 C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

add_compile_options(
        -Wall
        -Wextra
        -Wpedantic
        -Wconversion
        -Wsign-conversion
        -Wshadow
        -Wvla
        -Werror
        -Wwrite-strings
        -Wswitch-enum
        -Wmissing-prototypes
)

if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    add_compile_options(-fsanitize=address,undefined -fno-omit-frame-pointer)
    add_link_options(-fsanitize=address,undefined)
endif()

add_library(aoc_common common/aoc.c common/aoc.h)
target_include_directories(aoc_common PUBLIC common)

file(GLOB DAY_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/days/*.c)

foreach(src IN LISTS DAY_SOURCES)
    get_filename_component(name ${src} NAME_WE)
    add_executable(${name} ${src})
    target_link_libraries(${name} PRIVATE aoc_common)
endforeach()