cmake_minimum_required(VERSION 3.16)
project(LINUX_SYSTEM_MONITOR CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(monitor_core src/cpu.cpp src/memory.cpp src/network.cpp)
target_include_directories(monitor_core PUBLIC src)

add_executable(sysmon src/main.cpp)
target_link_libraries(sysmon PRIVATE monitor_core)

include(FetchContent)
FetchContent_Declare(googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.17.0)
FetchContent_MakeAvailable(googletest)

enable_testing()
add_executable(sysmon_tests tests/test_network.cpp tests/test_cpu.cpp tests/test_memory.cpp)
target_link_libraries(sysmon_tests PRIVATE monitor_core GTest::gtest_main)
include(GoogleTest)
gtest_discover_tests(sysmon_tests)

