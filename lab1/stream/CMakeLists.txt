cmake_minimum_required(VERSION 3.25)

project(top.stream LANGUAGES CXX)

find_package(fmt REQUIRED)

add_subdirectory(include/stream)
add_subdirectory(src/bin)
