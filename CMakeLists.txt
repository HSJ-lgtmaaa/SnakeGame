cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 11)

add_executable(SnakeGame snake.cpp)

if(WIN32)
    target_link_libraries(SnakeGame PRIVATE user32)
endif()