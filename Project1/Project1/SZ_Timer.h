#pragma once
#ifndef aTimerFILE
#define aTimerFILE
#include <iostream>
#include <SDL.h>
// written by oszymanezyk@lincoln.ac.uk
// part of games programming module
class SZ_Timer {
private:
    Uint32 startTicks; // The clock time when the timer started
    Uint32 totalTicks; // The total ticks accumulated
    int frameCount;    // Number of frames counted
    double averageTicksPerFrame; // Average ticks per frame

public:
    SZ_Timer();

    // Start/restart the timer
    void resetTicksTimer();

    // Get the number of milliseconds since the timer started
    int getTicks();

    // Get the average ticks per frame
    void updateAverageTicksPerFrame();
};
#endif