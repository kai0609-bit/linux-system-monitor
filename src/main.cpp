#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>

#include "cpu.h"

int main() {
    std::ifstream in1("/proc/stat");
    CpuTimes prev = parseCpuTimes(in1);
    std::this_thread::sleep_for(std::chrono::seconds(1));
    std::ifstream in2("/proc/stat");
    CpuTimes curr = parseCpuTimes(in2);
    
    std::cout << cpuUsage(prev, curr) << "%" << std::endl;
    return 0;
}
