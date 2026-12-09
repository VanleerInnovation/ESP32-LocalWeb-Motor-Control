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
    bool running;
    bool enabled;       
    Direction direction;
    MotionState state;
    bool fault;
    uint8_t currentSpeed;
    uint8_t targetSpeed;
    uint32_t uptime;
};

#endif