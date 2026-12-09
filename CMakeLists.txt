cmake_minimum_required(VERSION 3.16)
project(RailwayReservationSystem LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(railway
    main.cpp
    src/database.cpp
    src/date_utils.cpp
    src/train_service.cpp
    src/cli.cpp
    sqlite3.c
)
target_include_directories(railway PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_include_directories(railway PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
