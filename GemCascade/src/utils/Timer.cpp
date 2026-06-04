#include "utils/Timer.hpp"
#include <chrono>

Timer::Timer() : initialSeconds(0), isRunning(false) {}

void Timer::start(int seconds) {
    initialSeconds = seconds;
    startTime = std::chrono::steady_clock::now();
    isRunning = true;
}

int Timer::getRemainingSeconds() const {
    if (!isRunning) {
        return initialSeconds;
    }
    
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - startTime).count();
    
    int remaining = initialSeconds - static_cast<int>(elapsed);
    if (remaining < 0) remaining = 0;
    
    return remaining;
}

bool Timer::isTimeUp() const {
    return getRemainingSeconds() <= 0;
}

void Timer::stop() {
    isRunning = false;
}