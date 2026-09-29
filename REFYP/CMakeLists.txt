
cmake_minimum_required(VERSION 3.20)

project(REFYP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(refyp main.cpp)

find_package(SFML COMPONENTS Graphics Window System CONFIG REQUIRED)
target_link_libraries(refyp PRIVATE SFML::Graphics SFML::Window SFML::System)