cmake_minimum_required(VERSION 3.10)
project(SharedPtrProject)
set(CMAKE_CXX_STANDARD 23)

find_package(GTest REQUIRED)
include_directories(${GTEST_INCLUDE_DIRS})

add_executable(ant_program main.cpp)
add_executable(ant_tests "testy.cpp")

find_package(Threads REQUIRED)
#find_package(Boost REQUIRED)

target_link_libraries(ant_tests
    GTest::GTest
    GTest::Main
    Threads::Threads
)

target_compile_options(ant_tests PRIVATE -static-libstdc++)
target_link_options(ant_tests PRIVATE -static-libstdc++)

enable_testing()
