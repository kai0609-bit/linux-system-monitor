#include "cpu.h"

CpuTimes parseCpuTimes (std::istream& in) {
    CpuTimes c;
    std::string dummy;
    in >> dummy >> c.user >> c.nice >> c.system >> c.idle >> c.iowait >> c.irq >> c.softirq >> c.steal;
    return c;
}