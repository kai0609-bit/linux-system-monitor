#pragma once
#include <iostream>
#include <string>
#include <sstream>

struct MemInfo {
    unsigned long long total;
    unsigned long long available;
};

MemInfo parseMemInfo(std::istream& in);