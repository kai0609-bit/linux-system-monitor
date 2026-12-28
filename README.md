# Linux System Monitor

## What it does

This terminal application monitors live CPU, memory, and network usage on Linux. It reads system statistics from `/proc` and refreshes the values every second, reporting network speed separately for each interface except `lo`.

## Build and run

Linux, CMake 3.16 or later, and a C++17 compiler are required.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
./build/sysmon
```

## Screenshot

![Linux System Monitor screenshot](docs/screenshot.png)

## Verification

Network receive speed was tested by downloading a file with `curl` under a bandwidth limit. The output was compared with `ifstat`, and both tools reported comparable receive speeds. With the download limited to 1 MiB/s, both `sysmon` and `ifstat` reported about 1.1 MB/s. The extra is likely due to protocol headers.

![Network activity test](docs/internet_test.png)
