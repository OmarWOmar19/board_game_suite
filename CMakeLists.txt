cmake_minimum_required(VERSION 3.16)
project(board_game_suite LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(board_game_suite   
    main.cpp
)

target_include_directories(board_game_suite PRIVATE ${CMAKE_SOURCE_DIR})
