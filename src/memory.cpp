#include "memory.h"

#include <sstream>

MemInfo parseMemInfo(std::istream& in) {
    MemInfo m{};
    std::string line;

    bool gotTotal = false;
    bool gotAvailable = false;

    while (std::getline(in, line)) {
        std::istringstream iss(line);
        std::string name;
        unsigned long long value;
        
        if (!(iss >> name >> value)) continue;

        if (name == "MemTotal:") {
            m.total = value;
            gotTotal = true;
        }
        if (name == "MemAvailable:") {
            m.available = value;
            gotAvailable = true;
        }

        if (gotTotal && gotAvailable) break;

    }

    return m;
}