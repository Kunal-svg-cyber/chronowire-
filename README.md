# ChronoWire

High-performance market-data infrastructure in C++23: packet capture, NASDAQ ITCH 5.0
parsing, order-book reconstruction, and deterministic recording and replay.

## Build
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```

Sanitizer builds:
- `-DCW_SANITIZE=ON` for AddressSanitizer + UndefinedBehaviorSanitizer
- `-DCW_TSAN=ON` for ThreadSanitizer

## Requirements
- Linux x86-64
- GCC 13+ or Clang 17+ (C++23)
- CMake 3.20+, Ninja

## Notes
Performance figures are published only when backed by reproducible measurements that
include hardware and software metadata. Development and CI run on virtual machines, so
physical-NIC features such as AF_XDP zero-copy and NIC hardware timestamps are not
exercised there; the operating mode is detected and reported, never assumed.
