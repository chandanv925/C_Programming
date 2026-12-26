cmake_minimum_required(VERSION 3.15)

project(CProgrammingMaterial LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

file(GLOB_RECURSE C_SOURCES CONFIGURE_DEPENDS "*.c")

foreach(source IN LISTS C_SOURCES)
    get_filename_component(target_name "${source}" NAME_WE)
    add_executable("${target_name}" "${source}")

    if(MSVC)
        target_compile_options("${target_name}" PRIVATE /W4)
    else()
        target_compile_options("${target_name}" PRIVATE -Wall -Wextra -Wpedantic)
        if(NOT WIN32)
            target_link_libraries("${target_name}" PRIVATE m)
        endif()
    endif()
endforeach()
