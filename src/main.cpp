#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>

#include "cpu.h"
#include "memory.h"

int main() {
    // CPU usage
    // std::ifstream in1("/proc/stat");
    // CpuTimes prev = parseCpuTimes(in1);
    // std::this_thread::sleep_for(std::chrono::seconds(1));
    // std::ifstream in2("/proc/stat");
    // CpuTimes curr = parseCpuTimes(in2);
    
    // std::cout << cpuUsage(prev, curr) << "%" << std::endl;

    // Memory usage 
    std::ifstream in("/proc/meminfo");
    MemInfo m = parseMemInfo(in);
    if(m.total == 0) {
        std::cerr << "meminfo can't be read" << std::endl;
        return 1;
    }

    unsigned long long used = m.total - m.available;

    std::cout << "Memory used: " << used << " kB" << std::endl;
    std::cout << "Memory total: " << m.total << " kB" << std::endl;
    std::cout << "Memory usage: " << 100.0 * used / m.total << "%" << std::endl; 

    return 0;
}
