#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor
{
public:
    Motor() = default;

    void begin();

    void setDirection(bool forward);

    void setSpeed(uint8_t speed);

    void stop();

    bool isForward() const;

    uint8_t getSpeed() const;

private:
    bool forwardDirection = true;

    uint8_t currentSpeed = 0;
};

#endif