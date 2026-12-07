cmake_minimum_required(VERSION 4.1)
project(Assignment_3__XO_Games)

set(CMAKE_CXX_STANDARD 26)

add_executable(Assignment_3__XO_Games main.cpp
        XO_Game.cpp
        XO_Game.h
        XO-Windows.cpp
        BoardGame_Framework.h
        "ulitmate game.cpp"
        "Ultimate_XO_Game.h"
        Numerical_Game.h
        "numrical Game.cpp")
