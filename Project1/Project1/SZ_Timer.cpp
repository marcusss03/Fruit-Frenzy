#include "SZ_Timer.h"
SZ_Timer::SZ_Timer() : startTicks(0), totalTicks(0), frameCount(0), averageTicksPerFrame(0) {}

void SZ_Timer::resetTicksTimer() {
    startTicks = SDL_GetTicks();
    totalTicks = 0;
    frameCount = 0;
    averageTicksPerFrame = 0;
}

int SZ_Timer::getTicks() {
    Uint32 ticks = SDL_GetTicks() - startTicks;
    totalTicks += ticks;
    frameCount++;
    updateAverageTicksPerFrame();
    return ticks;
}

void SZ_Timer::updateAverageTicksPerFrame() {
    if (frameCount > 0) {
        averageTicksPerFrame = static_cast<double>(totalTicks) / frameCount;
    }
    else {
        averageTicksPerFrame = 0;
    }
}
