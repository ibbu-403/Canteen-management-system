// ============================================================
// Timer.h  --  ZAINAB
// F9: measures execution time with <chrono>.
// ============================================================
#pragma once
#include <chrono>

class Timer {
    std::chrono::high_resolution_clock::time_point t0;
public:
    void start() { t0 = std::chrono::high_resolution_clock::now(); }
    double stopMs() {                       // milliseconds since start()
        auto t1 = std::chrono::high_resolution_clock::now();
        return std::chrono::duration<double, std::milli>(t1 - t0).count();
    }
};
