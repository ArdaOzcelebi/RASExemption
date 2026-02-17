cmake_minimum_required(VERSION 3.11)
project(RotatingCircles C)

set(CMAKE_C_STANDARD 99)


include(FetchContent)
FetchContent_Declare(
  raylib
  GIT_REPOSITORY https://github.com/raysan5/raylib.git
  GIT_TAG        5.0
)
FetchContent_MakeAvailable(raylib)

add_executable(RotatingCircles main.c)

target_link_libraries(RotatingCircles raylib)

if(WIN32)
    target_link_libraries(RotatingCircles winmm gdi32)
endif()