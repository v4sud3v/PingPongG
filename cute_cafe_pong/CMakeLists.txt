cmake_minimum_required(VERSION 3.16)
project(CuteCafePong)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(game 
    main.cpp
    src/Game.cpp
    src/Player.cpp
    src/Paddle.cpp
    src/Ball.cpp
    src/Combo.cpp
)

target_link_libraries(game sfml-graphics sfml-window sfml-system)
