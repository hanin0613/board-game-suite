
cmake_minimum_required(VERSION 4.3)
project(CS213_Assignment3_NumericalTicTacToe)

set(CMAKE_CXX_STANDARD 23)

add_executable(CS213_Assignment3_NumericalTicTacToe
        main.cpp
        NumericalBoard.cpp
        NumericalPlayer.cpp
        NumericalUI.cpp
)
