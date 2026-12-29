cmake_minimum_required(VERSION 4.0)
project(robot C CXX)
find_package(v5gdb REQUIRED)
v5_program(robot SOURCES src PLATFORM pros::kernel LIBRARIES v5gdb::v5gdb)
