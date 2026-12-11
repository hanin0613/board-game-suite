cmake_minimum_required(VERSION 4.3)
project(PyramidBoard)

set(CMAKE_CXX_STANDARD 23)

add_executable(PyramidBoard main.cpp
        PyramidBoard.cpp
        PyramidBoard.h
        PyramidUI.cpp
        PyramidUI.h
        PyramidAIPlayer.cpp
        PyramidAIPlayer.h)
