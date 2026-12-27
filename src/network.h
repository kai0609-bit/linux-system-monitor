#pragma once

#include <string>
#include <iostream>
#include <vector>

struct NetDev {
    std::string interface;
    unsigned long long receive_bytes;
    unsigned long long transmit_bytes;
};

std::vector<NetDev> parseNetDev(std::istream& in);

double bytesPerSecond(unsigned long long prev, unsigned long long curr, double seconds);