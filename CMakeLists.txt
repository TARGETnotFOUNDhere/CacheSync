cmake_minimum_required(VERSION 3.14)
project(CacheSync VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Compiler warnings
if(MSVC)
    add_compile_options(/W4)
else()
    add_compile_options(-Wall -Wextra -O2)
endif()

# Collect all source files
file(GLOB_RECURSE SOURCES
    "src/**/*.cpp"
    "src/*.cpp"
)

add_executable(CacheSync
    main.cpp
    ${SOURCES}
)

target_include_directories(CacheSync PRIVATE include)

# Ensure data directory exists at build
file(MAKE_DIRECTORY ${CMAKE_BINARY_DIR}/data)
