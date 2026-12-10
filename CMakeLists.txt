cmake_minimum_required(VERSION 4.3)
project(FourByFourGame_)

set(CMAKE_CXX_STANDARD 20)

add_executable(FourByFourGame_
        main.cpp
        FourByFourBoard.cpp
        FourByFourUI.cpp
        FourByFourSmartPlayer.cpp
)
