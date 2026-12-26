#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>

#include "cpu.h"
#include "memory.h"

int main() {
    const char* const STAT_PATH = "/proc/stat";
    const char* const MEMINFO_PATH = "/proc/meminfo";

    std::ifstream in_first(STAT_PATH);
    CpuTimes prev = parseCpuTimes(in_first);
    
    while(true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::ifstream in_cpu(STAT_PATH);
        CpuTimes curr = parseCpuTimes(in_cpu);
        
        std::ifstream in_memory(MEMINFO_PATH);
        MemInfo m = parseMemInfo(in_memory);
        if(m.total == 0) {
            std::cerr << "meminfo can't be read" << std::endl;
            return 1;
        }

        unsigned long long used = m.total - m.available;

        std::cout << "\033[2J\033[H";

        std::cout << "CPU usage: " << cpuUsage(prev, curr) << "%" << std::endl;
        std::cout << "Memory used: " << used << " kB" << std::endl;
        std::cout << "Memory total: " << m.total << " kB" << std::endl;
        std::cout << "Memory usage: " << 100.0 * used / m.total << "%" << std::endl;

        prev = curr;
    }

    return 0;
}
