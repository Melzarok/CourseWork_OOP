cmake_minimum_required(VERSION 4.0)
project(CourseWork)

set(CMAKE_CXX_STANDARD 20)

set(SFML_DIR "C:/SFML/SFML-2.6.1/lib/cmake/SFML")

find_package(SFML 2.6 COMPONENTS graphics window system REQUIRED)

add_executable(CourseWork main.cpp
        Ship.h
        Board.h
        Game.h)

target_link_libraries(CourseWork sfml-graphics sfml-window sfml-system)