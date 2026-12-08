# ChronoWire 2.0

High-performance market-data infrastructure in C++23: packet capture, ITCH 5.0 parsing,
order-book reconstruction, deterministic recording and replay.

**Status:** Phase 1 (foundation) in progress. Performance numbers will only be published
when backed by reproducible experiments.

## Build
```bash
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build
ctest --test-dir build --output-on-failure
```
Sanitizer builds: `-DCW_SANITIZE=ON` (ASan+UBSan) or `-DCW_TSAN=ON` (ThreadSanitizer).

## Roadmap
1. Foundation: SPSC queue, arena, buffer pool, CI
2. Packet + ITCH parser, fuzzing
3. Order book, sequence manager, simulated recovery
4. Benchmark framework
5. XDP / AF_XDP with socket fallback
6. io_uring recording + crash recovery
7. Timestamping + deterministic replay
8. Performance experiments
9. Reliability + final report

## Known environment limits
Developed on cloud VMs: no physical NIC, so AF_XDP zero-copy and NIC hardware timestamps
are not exercised. Operating mode is detected and reported, never assumed.
