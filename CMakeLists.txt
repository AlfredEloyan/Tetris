cmake_minimum_required(VERSION 3.16)
project(Tetris LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Widgets)

add_executable(Tetris WIN32 MACOSX_BUNDLE
    main.cpp
    Game.h Game.cpp
    Piece.h Piece.cpp
    GameWindow.h GameWindow.cpp
)

target_link_libraries(Tetris PRIVATE Qt${QT_VERSION_MAJOR}::Widgets)
