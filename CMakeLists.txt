cmake_minimum_required(VERSION 3.16)

project(DucoWorkbench LANGUAGES C CXX)

set(CMAKE_C_STANDARD 99)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
    add_compile_options(/utf-8)
endif()

add_subdirectory(DucoCobotAPI_cpp)
add_subdirectory(DucoCobotUI)

# Static CRT linkage for all targets
if(MSVC)
    set_property(TARGET DucoCobotAPI DucoCobotUI PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded")
endif()
