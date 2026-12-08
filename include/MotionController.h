#ifndef MOTION_CONTROLLER_H
#define MOTION_CONTROLLER_H

#include "Motor.h"
#include "Types.h"
#include "Config.h"

class MotionController
{
public:

    MotionController(Motor& motor);

    void begin();
    void update();

    void setTargetSpeed(uint8_t speed);

    void forward();
    void reverse();
    void stop();

    uint8_t getTargetSpeed() const;
    uint8_t getCurrentSpeed() const;

    bool isRunning() const;
    bool isForward() const;

    MotionState getState() const;
    Direction getDirection() const;
    MotionStatus getStatus() const;

private:

    Motor& motor;

    uint8_t targetSpeed = 0;
    uint8_t currentSpeed = 0;

    MotionState state = MotionState::Stopped;
    Direction direction = Direction::Forward;

    unsigned long lastUpdate = 0;

};

#endif