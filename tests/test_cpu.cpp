#include "cpu.h"

#include <gtest/gtest.h>
#include <sstream>

TEST(ParseCpuTimesTest, ReadsEachColumn) {
    std::istringstream in("cpu  100 200 300 400 500 600 700 800 0 0\n");

    CpuTimes c = parseCpuTimes(in);

    EXPECT_EQ(c.user, 100);
    EXPECT_EQ(c.nice, 200);
    EXPECT_EQ(c.system, 300);
    EXPECT_EQ(c.idle, 400);
    EXPECT_EQ(c.iowait, 500);
    EXPECT_EQ(c.irq, 600);
    EXPECT_EQ(c.softirq, 700);
    EXPECT_EQ(c.steal, 800);
}

TEST(CpuUsageTest, CalculatesUsageFromTwoSamples) {
    CpuTimes prev{1000, 0, 500, 8000, 500, 0, 0, 0};
    CpuTimes curr{1060, 0, 535, 8885, 520, 0, 0, 0};

    EXPECT_NEAR(cpuUsage(prev, curr), 9.5, 1e-9);
}

TEST(CpuUsageTest, ReturnsZeroWhenTotalTimeDoesNotChange) {
    CpuTimes prev{1000, 0, 500, 8000, 500, 0, 0, 0};
    CpuTimes curr{1000, 0, 500, 8000, 500, 0, 0, 0};

    EXPECT_DOUBLE_EQ(cpuUsage(prev, curr), 0.0);
}