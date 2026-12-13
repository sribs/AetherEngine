cmake_minimum_required(VERSION 3.16)

project(aetherengine LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

option(ENABLE_TSAN "Enable ThreadSanitizer (-fsanitize=thread)" ON)

# Automatically discover all .c and .h files in the project
file(GLOB_RECURSE AETHER_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.c"
)

file(GLOB_RECURSE AETHER_HEADERS CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/*.h"
)

# Exclude CMake's internal build directory from the glob
list(FILTER AETHER_SOURCES EXCLUDE REGEX "${CMAKE_BINARY_DIR}/.*")
list(FILTER AETHER_HEADERS EXCLUDE REGEX "${CMAKE_BINARY_DIR}/.*")

add_executable(aetherengine
    ${AETHER_SOURCES}
    ${AETHER_HEADERS}
)

target_include_directories(aetherengine
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

if(ENABLE_TSAN)
    target_compile_options(aetherengine PRIVATE -fsanitize=thread -g -O1 -fno-omit-frame-pointer)
    target_link_options(aetherengine PRIVATE -fsanitize=thread)
endif()

install(TARGETS aetherengine RUNTIME DESTINATION bin)
