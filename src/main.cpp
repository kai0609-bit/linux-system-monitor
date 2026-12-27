#include "cpu.h"
#include "memory.h"
#include "network.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>

int main() {
    // const char* const STAT_PATH = "/proc/stat";
    // const char* const MEMINFO_PATH = "/proc/meminfo";

    // std::ifstream in_first(STAT_PATH);
    // CpuTimes prev = parseCpuTimes(in_first);
    
    // while(true) {
    //     std::this_thread::sleep_for(std::chrono::seconds(1));

    //     std::ifstream in_cpu(STAT_PATH);
    //     CpuTimes curr = parseCpuTimes(in_cpu);
        
    //     std::ifstream in_memory(MEMINFO_PATH);
    //     MemInfo m = parseMemInfo(in_memory);
    //     if(m.total == 0) {
    //         std::cerr << "meminfo can't be read" << std::endl;
    //         return 1;
    //     }

    //     unsigned long long used = m.total - m.available;

    //     std::cout << "\033[2J\033[H";

    //     std::cout << "CPU usage: " << cpuUsage(prev, curr) << "%" << std::endl;
    //     std::cout << "Memory used: " << used << " kB" << std::endl;
    //     std::cout << "Memory total: " << m.total << " kB" << std::endl;
    //     std::cout << "Memory usage: " << 100.0 * used / m.total << "%" << std::endl;

    //     prev = curr;
    // }

    const char* const NetDev_Path = "/proc/net/dev";
    std::ifstream in(NetDev_Path);
    if (!in) {
        std::cerr << "File can't be opend" << std::endl;
        return 1; 
    }

    std::vector<NetDev> devices = parseNetDev(in);

    for (const NetDev& d : devices) {
        std::cout << d.interface 
                  << " Receive: " << d.receive_bytes << " bytes"
                  << " Transmit: " << d.transmit_bytes << " bytes"
                  << std::endl;
    }

    return 0;
}
