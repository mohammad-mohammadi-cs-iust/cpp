#pragma once

#include <chrono>

class Timer {
private:
    std::chrono::steady_clock::time_point startTime;
    int initialSeconds;
    bool isRunning;

public:
    Timer();

    void start(int seconds);
    int getRemainingSeconds() const;
    bool isTimeUp() const;
    void stop();
};