# 1. Set the minimum version of CMake required to run this script
cmake_minimum_required(VERSION 3.15)

# 2. Define your project name and programming language
project(LockFreeBuffer LANGUAGES CXX)

# 3. Tell CMake we strictly want to use C++20 (required for our std::jthread!)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 4. Create your executable program
# Syntax: add_executable(ProgramName source_files.cpp)
add_executable(buffer_app main.cpp)

# 5. Linux/macOS specific: Ensure the multi-threading library (pthread) is linked
find_package(Threads REQUIRED)
target_link_libraries(buffer_app PRIVATE Threads::Threads)