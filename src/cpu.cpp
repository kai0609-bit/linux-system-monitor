#include "cpu.h"

CpuTimes parseCpuTimes (std::istream& in) {
    CpuTimes c{};
    std::string dummy;
    in >> dummy >> c.user >> c.nice >> c.system >> c.idle >> c.iowait >> c.irq >> c.softirq >> c.steal;
    return c;
}

unsigned long long totalTime(const CpuTimes& t) {
    return t.user + t.nice + t.system + t.idle + t.iowait + t.irq + t.softirq + t.steal;
}

unsigned long long idleTime(const CpuTimes& t) {
    return t.idle + t.iowait;
}

double cpuUsage(const CpuTimes& prev, const CpuTimes& curr) {
    double total_dif = totalTime(curr) - totalTime(prev);
    if (total_dif == 0) return 0.0;
    double total_used = total_dif - (idleTime(curr) - idleTime(prev));

    return total_used / total_dif * 100;
}