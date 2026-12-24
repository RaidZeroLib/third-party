cmake_minimum_required(VERSION 4.0)
project(v5gdb_test C CXX)

find_package(v5-cmake REQUIRED)
find_package(pros REQUIRED)
find_package(v5gdb REQUIRED)

v5_program(robot SOURCES main.cpp PLATFORM pros::kernel LIBRARIES v5gdb::v5gdb)
