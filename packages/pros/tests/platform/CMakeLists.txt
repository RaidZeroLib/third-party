# A program on whichever platform the environment has, found through v5-platform: here PROS
cmake_minimum_required(VERSION 4.0)
project(platform C CXX)

find_package(v5-cmake REQUIRED)
find_package(v5-platform REQUIRED)
if(NOT V5_PLATFORM STREQUAL "pros")
    message(FATAL_ERROR "V5_PLATFORM is \"${V5_PLATFORM}\", not pros")
endif()
# Finding it again, as a library's file does after the project's, works
find_package(v5-platform REQUIRED)
v5_program(robot SOURCES src PLATFORM v5::platform)
