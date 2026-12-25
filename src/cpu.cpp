#include "cpu.h"

CpuTimes parseCpuTimes (std::istream& in) {
    CpuTimes c{};
    std::string dummy;
    in >> dummy >> c.user >> c.nice >> c.system >> c.idle >> c.iowait >> c.irq >> c.softirq >> c.steal;
    return c;
}

double cpuUsage(const CpuTimes& prev, const CpuTimes& curr) {
    double total_prev = prev.user + prev.nice + prev.system + prev.idle + prev.iowait + prev.irq + prev.softirq + prev.steal;
    double total_curr = curr.user + curr.nice + curr.system + curr.idle + curr.iowait + curr.irq + curr.softirq + curr.steal;

    double used_prev = prev.user + prev.nice + prev.system + prev.irq + prev.softirq + prev.steal;
    double used_curr = curr.user + curr.nice + curr.system + curr.irq + curr.softirq + curr.steal;

    double total_dif = total_curr - total_prev;
    if (total_dif == 0) return 0.0;
    double total_used = used_curr - used_prev;

    return total_used / total_dif * 100;
}