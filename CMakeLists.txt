cmake_minimum_required(VERSION 3.15)

project(LockFreeBuffer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(buffer_app main.cpp)

find_package(Threads REQUIRED)
target_link_libraries(buffer_app PRIVATE Threads::Threads)
