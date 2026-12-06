#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

class Motor
{
public:
    void begin();

    void forward(uint8_t speed);
    void reverse(uint8_t speed);
    void stop();

    // NEW
    void setSpeed(uint8_t speed);
    void setDirection(bool forward);

private:
    uint8_t currentSpeed = 0;
    bool currentDirection = true;
};

#endif