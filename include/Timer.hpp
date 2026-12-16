#pragma once
#include <chrono>
#include <iostream>
#include <string>

class Timer {
private:
    std::chrono::high_resolution_clock::time_point startTime;

public:
    Timer() { start(); }
    
    void start() {
        startTime = std::chrono::high_resolution_clock::now();
    }

    long long elapsedMicroseconds() const {
        auto endTime = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime);
        return duration.count();
    }

    double elapsedMilliseconds() const {
        return elapsedMicroseconds() / 1000.0;
    }
};