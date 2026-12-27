#pragma once

#include <string>
#include <iostream>
#include <sstream>
#include <vector>

struct NetDev {
    std::string interface;
    unsigned long long receive_bytes;
    unsigned long long transmit_bytes;
};

std::vector<NetDev> parseNetDev(std::istream& in);