#include <iostream>
#include <fstream>

#include "cpu.h"

int main() {
    std::ifstream in("/proc/stat");
    CpuTimes c = parseCpuTimes(in);
    std::cout << c.user << " " << c.idle << std::endl; 
    return 0;
}
