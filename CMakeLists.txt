cmake_minimum_required(VERSION 3.16)
project(solar_elevation_calc VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(WIN32)
    set(SOURCES
        src/main.cpp
        src/solarcalculator.cpp
        src/solarcalculator.h
    )
    add_executable(${PROJECT_NAME} WIN32 ${SOURCES})
    target_include_directories(${PROJECT_NAME} PRIVATE src)
    target_link_libraries(${PROJECT_NAME} PRIVATE comctl32 user32 gdi32)
else()
    message(FATAL_ERROR "This project uses Win32 API and only supports Windows.")
endif()
