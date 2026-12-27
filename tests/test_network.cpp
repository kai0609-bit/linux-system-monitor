#include "network.h"

#include <gtest/gtest.h>
#include <sstream>

TEST(parseNetDevTest, ExcludesLoopback) {
    std::istringstream in(
        "header1\n"
        "header2\n"
        "    lo: 500 5 0 0 0 0 0 0 600 6 0 0 0 0 0 0\n"
        "  eth0: 100 1 0 0 0 0 0 0 200 2 0 0 0 0 0 0\n");

    auto devices = parseNetDev(in);

    ASSERT_EQ(devices.size(), 1);
    EXPECT_EQ(devices[0].interface, "eth0");
    EXPECT_EQ(devices[0].receive_bytes, 100);
    EXPECT_EQ(devices[0].transmit_bytes, 200);
}

TEST(BytesPerSecondTest, ReturnsDifferenceDividedByDuration) {
    unsigned long long prev = 1000;
    unsigned long long curr = 5000;
    double seconds = 2.0;

    EXPECT_DOUBLE_EQ(bytesPerSecond(prev, curr, seconds), 2000);
}

TEST(BytesPerSecondTest, ReturnsZeroWhenCounterDecreases) {
    unsigned long long prev = 5000;
    unsigned long long curr = 1000;
    double seconds = 2.0;

    EXPECT_DOUBLER_EQ(bytesPerSecond(prev, curr, seconds), 0);
}