#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor
{
public:
    void begin();

    void setDirection(bool forward);
    void setSpeed(uint8_t speed);
    void stop();

private:
    bool forwardDirection = true;
    uint8_t currentSpeed = 0;
};

#endif