cmake_minimum_required(VERSION 3.16)

project(VPN LANGUAGES C)

if(NOT WIN32)
    message(FATAL_ERROR "This project uses Winsock and only builds on Windows.")
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

# Default to a Debug build when no build type is given (single-config generators).
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

# Put both executables directly in the build folder (e.g. build/udpsend.exe).
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR})

foreach(tool udpsend udprecv)
    add_executable(${tool} ${tool}.c)

    # inet_pton/inet_ntop need Windows Vista (0x0600) or newer headers on MinGW.
    target_compile_definitions(${tool} PRIVATE
        _WIN32_WINNT=0x0600
        WIN32_LEAN_AND_MEAN
        $<$<C_COMPILER_ID:MSVC>:_CRT_SECURE_NO_WARNINGS _WINSOCK_DEPRECATED_NO_WARNINGS>
    )

    target_link_libraries(${tool} PRIVATE ws2_32)

    if(MSVC)
        target_compile_options(${tool} PRIVATE /W4)
    else()
        target_compile_options(${tool} PRIVATE -Wall -Wextra)
    endif()
endforeach()
