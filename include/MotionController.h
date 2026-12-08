#ifndef MOTION_CONTROLLER_H
#define MOTION_CONTROLLER_H

#include "Motor.h"

class MotionController
{
public:
    MotionController(Motor& motor);

    void begin();
    void update();

    // Commands from the web page
    void setTargetSpeed(uint8_t speed);
    void forward();
    void reverse();
    void stop();

    // Status (Declerations)
    uint8_t getTargetSpeed() const;
    uint8_t getCurrentSpeed() const;
    bool isRunning() const;
    bool isForward() const;

private:
    Motor& motor;

    uint8_t targetSpeed = 0;
    uint8_t currentSpeed = 0;

    bool directionForward = true;

    unsigned long lastUpdate = 0;

    const uint16_t updateTime = 10;
    const uint8_t rampStep = 1;
};

#endif