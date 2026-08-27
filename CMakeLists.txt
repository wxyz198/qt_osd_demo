cmake_minimum_required(VERSION 3.16)
project(qt_osd_demo LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt6 COMPONENTS Widgets REQUIRED)

add_executable(qt_osd_demo
    main.cpp
)

target_link_libraries(qt_osd_demo PRIVATE
    Qt6::Widgets
)
