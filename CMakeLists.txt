cmake_minimum_required(VERSION 3.21)
project(OpacityInput VERSION 0.2.0)

add_library(${PROJECT_NAME} SHARED src/main.cpp)

include($ENV{GEODE_SDK}/cmake/Geode.cmake)
setup_geode_mod(${PROJECT_NAME})
