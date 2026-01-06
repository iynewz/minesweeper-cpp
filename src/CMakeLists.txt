cmake_minimum_required(VERSION 3.15)
project(minesweeper LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(ftxui CONFIG REQUIRED)

add_executable(minesweeper
    main.cpp
    Game.cpp
    Board.cpp
)

target_include_directories(minesweeper PRIVATE .)

target_link_libraries(minesweeper
    ftxui::screen
    ftxui::dom
    ftxui::component
)