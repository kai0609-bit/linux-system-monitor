#include "memory.h"

#include <gtest/gtest.h>
#include <sstream>

TEST(ParseMemInfoTest, FindsFieldsByNameRegardlessOfOrder) {
    std::istringstream in(
        "MemFree:          111 kB\n"
        "MemAvailable:    4000 kB\n"
        "Buffers:          222 kB\n"
        "MemTotal:        8000 kB\n");

    MemInfo m = parseMemInfo(in);

    EXPECT_EQ(m.total, 8000);
    EXPECT_EQ(m.available, 4000);
}