cmake_minimum_required(VERSION 4.1)
project(Assignment_3__XO_Games)

set(CMAKE_CXX_STANDARD 26)

add_executable(Assignment_3__XO_Games main.cpp
        XO_Game.cpp
        XO_Game.h
        XO-Windows.cpp
        BoardGame_Framework.h
        Ultimate_XO_Game.cpp
        Ultimate_XO_Game.h
        Numerical_XO_Game.h
        Numrical_XO_Game.cpp
        Misère_XO.cpp
        Misère_XO.h)
