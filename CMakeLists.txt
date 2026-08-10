cmake_minimum_required(VERSION 3.29)
project(mtam4)

set(CMAKE_CXX_STANDARD 14)

include_directories(.)
include_directories(Events)
include_directories(Players)

add_executable(mtam4
    Events/Event.h
    Events/Events.cpp
    Players/Player.cpp
    Players/Player.h
    TechnionMatam/HW2/tests/tests.cpp
    TechnionMatam/HW3/tests/tests.cpp
    main.cpp
    MatamStory.cpp
    MatamStory.h
    Utilities.cpp
    Utilities.h)
