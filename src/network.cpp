#include "network.h"

#include <sstream>

std::vector<NetDev> parseNetDev(std::istream& in) {
    std::vector<NetDev> devices;
    std::string line;

    for (int i = 0; i < 2 && std::getline(in, line); ++i) {}

    while(std::getline(in, line)) {
        std::istringstream iss(line);
        std::string name;
        if(!std::getline(iss >> std::ws, name, ':')) continue;
        if(name == "lo") continue;

        unsigned long long rx, tx, unused;
        iss >> rx;
        for (int i = 0; i < 7; ++i) iss >> unused;
        iss >> tx;
        
        NetDev n{};
        n.interface = name;
        n.receive_bytes = rx;
        n.transmit_bytes = tx;

        devices.push_back(n);
    }
    return devices;
}

double bytesPerSecond(unsigned long long prev, unsigned long long curr, double seconds) {
    if (curr < prev || seconds <= 0.0) return 0;

    return (curr - prev) / seconds;
}