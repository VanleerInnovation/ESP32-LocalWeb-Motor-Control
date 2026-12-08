#ifndef TYPES_H
#define TYPES_H

#include <Arduino.h>

enum class Direction
{
    Forward,
    Reverse
};

enum class MotionState
{
    Stopped,
    Accelerating,
    Running,
    Decelerating,
    WaitingForReverse,
    ChangingDirection,
    Fault
};

struct MotionStatus
{
    MotionState state = MotionState::Stopped;

    Direction direction = Direction::Forward;

    bool running = false;

    bool fault = false;

    uint8_t currentSpeed = 0;

    uint8_t targetSpeed = 0;

    unsigned long uptime = 0;
};

#endif