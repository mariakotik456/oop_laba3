cmake_minimum_required(VERSION 3.10)
project(laba3)

set(CMAKE_CXX_STANDARD 14)

find_package(GTest REQUIRED)
find_package(Threads REQUIRED)

add_executable(lab3_main 
    src/main.cpp 
    src/Pentagon.cpp 
    src/Hexagon.cpp 
    src/Rhombus.cpp 
    src/Array.cpp
)
target_include_directories(lab3_main PRIVATE include)

add_executable(lab3_test 
    tests/test_main.cpp 
    tests/test_figures.cpp 
    src/Pentagon.cpp 
    src/Hexagon.cpp 
    src/Rhombus.cpp 
    src/Array.cpp
)
target_include_directories(lab3_test PRIVATE include)
target_link_libraries(lab3_test GTest::gtest_main Threads::Threads)