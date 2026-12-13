cmake_minimum_required(VERSION 3.0)

project(aetherengine LANGUAGES C)

add_executable(aetherengine main.c)

install(TARGETS aetherengine RUNTIME DESTINATION bin)
