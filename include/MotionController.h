#ifndef MOTION_CONTROLLER_H
#define MOTION_CONTROLLER_H

#include <Arduino.h>

#include "Motor.h"
#include "Types.h"

class MotionController
{
public:
    explicit MotionController(Motor& motor);

    // Lifecycle
    void begin();
    void update();

    // Motion Commands
    void forward();
    void reverse();
    void stop();

    void setTargetSpeed(uint8_t speed);

    // Status
    MotionStatus getStatus() const;

    MotionState getState() const;
    Direction getDirection() const;

    bool isRunning() const;
    bool isForward() const;

    uint8_t getCurrentSpeed() const;
    uint8_t getTargetSpeed() const;

private:
    //---------------------------------------
    // Hardware
    //---------------------------------------

    Motor& motor;

    //---------------------------------------
    // Runtime Status
    //---------------------------------------

    MotionStatus status;

    //---------------------------------------
    // Requested Motion
    //---------------------------------------

    Direction requestedDirection = Direction::Forward;

    //---------------------------------------
    // Timers
    //---------------------------------------

    unsigned long lastRampUpdate = 0;
    unsigned long stateStartTime = 0;

    //---------------------------------------
    // Internal Functions
    //---------------------------------------

    void enterState(MotionState newState);

    void updateStateMachine();

    void updateRamp();

    void applyMotorOutputs();
};

#endif