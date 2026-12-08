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
    ChangingDirection,
    Fault
};

struct MotionStatus
{
    bool running;
    Direction direction;
    MotionState state;
    uint8_t currentSpeed;
    uint8_t targetSpeed;
};

#endif