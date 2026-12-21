cmake_minimum_required(VERSION 3.16)

project(VPN LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Default to a Debug build when no build type is given (single-config generators).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Settings shared by every program in every step.
function(vpn_setup_target target)
    if(WIN32)
        # inet_pton/inet_ntop need Windows Vista (0x0600) or newer headers on MinGW.
        target_compile_definitions(${target} PRIVATE
            _WIN32_WINNT=0x0600
            WIN32_LEAN_AND_MEAN
            $<$<C_COMPILER_ID:MSVC>:_CRT_SECURE_NO_WARNINGS _WINSOCK_DEPRECATED_NO_WARNINGS>
        )
        target_link_libraries(${target} PRIVATE ws2_32)
    endif()

    if(MSVC)
        target_compile_options(${target} PRIVATE /W4)
    else()
        target_compile_options(${target} PRIVATE -Wall -Wextra)
    endif()
endfunction()

# Every folder named "<number>. <title>" is a step. For each step:
#   - every .c file in the folder becomes its own program, named after the file
#     (udpsend.c -> udpsend.exe),
#   - the programs are written to "<step folder>/build/",
#   - a target "step<number>" builds just that step's programs.
# A step that needs more than one .c file per program can have its own
# CMakeLists.txt instead; it is then used in place of the rule above.
file(GLOB step_dirs LIST_DIRECTORIES true RELATIVE ${CMAKE_SOURCE_DIR} ${CMAKE_SOURCE_DIR}/*)
list(SORT step_dirs COMPARE NATURAL)

foreach(step_dir IN LISTS step_dirs)
    if(NOT IS_DIRECTORY ${CMAKE_SOURCE_DIR}/${step_dir})
        continue()
    endif()
    if(NOT step_dir MATCHES "^([0-9]+)\\. ")
        continue()
    endif()
    set(step step${CMAKE_MATCH_1})
    set(step_src ${CMAKE_SOURCE_DIR}/${step_dir})

    add_custom_target(${step})

    if(EXISTS ${step_src}/CMakeLists.txt)
        set(VPN_STEP ${step})
        set(VPN_STEP_OUTPUT_DIR ${step_src}/build)
        add_subdirectory(${step_src} ${CMAKE_BINARY_DIR}/${step})
        continue()
    endif()

    file(GLOB sources CONFIGURE_DEPENDS ${step_src}/*.c)
    foreach(source IN LISTS sources)
        get_filename_component(program ${source} NAME_WE)
        set(target ${step}_${program})

        add_executable(${target} ${source})
        vpn_setup_target(${target})
        set_target_properties(${target} PROPERTIES
            OUTPUT_NAME ${program}
            # The $<0:> keeps Visual Studio from adding a Debug/ or Release/ subfolder.
            RUNTIME_OUTPUT_DIRECTORY ${step_src}/build/$<0:>
        )
        add_dependencies(${step} ${target})
    endforeach()
endforeach()
