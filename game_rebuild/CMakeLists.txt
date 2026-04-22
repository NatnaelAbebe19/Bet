cmake_minimum_required(VERSION 3.11)
project(VisionViewerRebuild)

set(CMAKE_CXX_STANDARD 17)

add_subdirectory(raylib)

add_executable(VisionViewer src/main.cpp src/game/ConfigParser.cpp)
target_link_libraries(VisionViewer PRIVATE raylib)
