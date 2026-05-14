cmake_minimum_required(VERSION 3.16)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS UNICODE _UNICODE NOMINMAX WIN32_LEAN_AND_MEAN)
    add_compile_options(/utf-8)
endif()

set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/MainWindow.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/MainWindow.h
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/RobotBackend.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/../src/RobotBackend.h
)

add_executable(DucoCobotUI WIN32 ${SOURCES})

target_include_directories(DucoCobotUI PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/../src
    ${CMAKE_CURRENT_SOURCE_DIR}/../DucoCobotAPI_cpp/src
)

target_link_libraries(DucoCobotUI PRIVATE
    DucoCobotAPI
    ws2_32
    Comctl32.lib
)
