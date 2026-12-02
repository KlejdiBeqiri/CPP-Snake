cmake_minimum_required(VERSION 4.0)
project(snake)

set(CMAKE_CXX_STANDARD 20)

list(APPEND CMAKE_PREFIX_PATH "/opt/homebrew/opt/raylib")

find_package(raylib REQUIRED)

add_executable(snake main.cpp)

target_link_libraries(snake PRIVATE raylib)

if (APPLE)
    target_link_libraries(snake PRIVATE
            "-framework IOKit"
            "-framework Cocoa"
            "-framework OpenGL")
endif()