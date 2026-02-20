cmake_minimum_required(VERSION 3.16)
project(Idle)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES src/*.cpp)

add_executable(Idle ${SOURCES})

# Your includes
target_include_directories(Idle PRIVATE include)
target_include_directories(Idle PRIVATE "${CMAKE_SOURCE_DIR}/../raylib/include")

# Link raylib + Windows libs
target_link_libraries(Idle PRIVATE
    "${CMAKE_SOURCE_DIR}/../raylib/lib/libraylib.a"
    winmm
    gdi32
)

target_link_options(Idle PRIVATE
    -static
    -static-libgcc
    -static-libstdc++
)
