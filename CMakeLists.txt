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
        Misère_XO.h
        FourInRow_Game.h
        FourInRow_Game.cpp
        Infinity_Game.cpp
        Infinity_Game.h
        5x5_XO_Game.cpp
        5x5_XO_Game.h
        SUS_Game.cpp
        SUS_Game.h
        Word_XO_Game.cpp
        Word_XO_Game.h
        diamond_xo.cpp
        diamond_xo.h
        player.h
        pyramidboard.h
        pyramidboard.h
        pyramid_game.cpp
        4x4_XO.cpp
        4x4_XO.h
        4x4_board.h
)

set_source_files_properties(pyramid_game.cpp PROPERTIES COMPILE_DEFINITIONS main=pyramid_main)
set_source_files_properties(4x4_XO.cpp PROPERTIES COMPILE_DEFINITIONS main=fourbyfour_main)
configure_file(dic.txt ${CMAKE_BINARY_DIR}/dic.txt COPYONLY)