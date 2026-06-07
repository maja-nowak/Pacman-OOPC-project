cmake_minimum_required(VERSION 3.22)
project(Pacman)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Set the path to your Qt5 installation
set(CMAKE_PREFIX_PATH "usr/lib/x86_64-linux-gnu/cmake/Qt5/Qt5Config.cmake")

find_package(Qt5 COMPONENTS
        Core
        REQUIRED)

find_package(Qt5 COMPONENTS Widgets REQUIRED)

add_executable (Pacman main.cpp
		characters/character.h characters/character.cpp
        	characters/player.h characters/player.cpp
        	constants.h

        map/tile.h map/tile.cpp
        collisionhandler.h collisionhandler.cpp
        map/boardhandler.h map/boardhandler.cpp
        characters/ghost.h characters/ghost.cpp
        resources.qrc
        characters/pink.h characters/pink.cpp
        map/point.h map/point.cpp
        characters/blue.h characters/blue.cpp
        characters/green.h characters/green.cpp
        characters/yellow.h characters/yellow.cpp
        mainwindow.cpp
        mainwindow.h
        mainwindow.ui)

target_link_libraries(Pacman
        Qt5::Core
        Qt5::Widgets
)