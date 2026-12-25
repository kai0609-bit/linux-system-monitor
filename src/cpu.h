#pragma once
#include <iostream>
#include <string>

struct CpuTimes{
    unsigned long long user;
    unsigned long long nice;
    unsigned long long system;
    unsigned long long idle;
    unsigned long long iowait;
    unsigned long long irq;
    unsigned long long softirq;
    unsigned long long steal;
};

CpuTimes parseCpuTimes(std::istream& in);

double cpuUsage(const CpuTimes& prev, const CpuTimes& curr);