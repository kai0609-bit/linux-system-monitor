cmake_minimum_required(VERSION 3.16)
project(LINUX_SYSTEM_MONITOR CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(sysmon
    src/main.cpp
    src/cpu.cpp
    src/memory.cpp
    src/network.cpp
)

