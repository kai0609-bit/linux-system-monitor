#include "cpu.h"
#include "memory.h"
#include "network.h"

#include <iostream>
#include <fstream>
#include <chrono>
#include <thread>
#include <iomanip>

int main() {
    const char* const STAT_PATH = "/proc/stat";
    const char* const MEMINFO_PATH = "/proc/meminfo";
    const char* const NETDEV_PATH = "/proc/net/dev";  

    std::ifstream in_first_cpu(STAT_PATH);
    if(!in_first_cpu) {
        std::cerr << STAT_PATH << " can't be opened" << std::endl;
        return 1; 
    }
    CpuTimes prev = parseCpuTimes(in_first_cpu);

    std::ifstream in_first_net(NETDEV_PATH);
    if (!in_first_net) {
        std::cerr << NETDEV_PATH << " can't be opened" << std::endl;
        return 1; 
    }
    std::vector<NetDev> prev_devices = parseNetDev(in_first_net);
    auto start = std::chrono::steady_clock::now();  
    
    while(true) {
        std::this_thread::sleep_for(std::chrono::seconds(1));

        std::ifstream in_cpu(STAT_PATH);
        if(!in_cpu) {
            std::cerr << STAT_PATH << " can't be opened" << std::endl;
            return 1; 
        }
        CpuTimes curr = parseCpuTimes(in_cpu);
        
        std::ifstream in_memory(MEMINFO_PATH);
        MemInfo m = parseMemInfo(in_memory);
        if(m.total == 0) {
            std::cerr << MEMINFO_PATH << " can't be read" << std::endl;
            return 1;
        }

        unsigned long long used = m.total - m.available;

        std::ifstream in_net(NETDEV_PATH);
        if (!in_net) {
            std::cerr << NETDEV_PATH << " can't be opened" << std::endl;
            return 1; 
        }
        std::vector<NetDev> curr_devices = parseNetDev(in_net);
        auto end = std::chrono::steady_clock::now();
        double seconds = std::chrono::duration<double>(end - start).count();

        std::cout << "\033[2J\033[H";
        std::cout << std::fixed << std::setprecision(1);

        std::cout << "CPU usage: " << cpuUsage(prev, curr) << "%" << std::endl;
        std::cout << "Memory used: " << used << " kB" << std::endl;
        std::cout << "Memory total: " << m.total << " kB" << std::endl;
        std::cout << "Memory usage: " << 100.0 * used / m.total << "%" << std::endl;
        for (const NetDev& d : prev_devices) {
            for (const NetDev& n : curr_devices) {
                if (n.interface == d.interface) {
                    double receive_speed = bytesPerSecond(d.receive_bytes, n.receive_bytes, seconds);
                    double transmit_speed = bytesPerSecond(d.transmit_bytes, n.transmit_bytes, seconds);

                    std::cout << n.interface << " Receive speed: " << receive_speed << " B/s" << std::endl;
                    std::cout << n.interface << " Transmit speed: " << transmit_speed << " B/s" << std::endl;
                }
            }
        }
        prev = curr;
        prev_devices = curr_devices;
        start = end;
    }
    return 0;
}
