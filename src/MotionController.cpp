#include "MotionController.h"

MotionController::MotionController(Motor& motor)
    : motor(motor)
{
}

void MotionController::begin()
{
    currentSpeed = 0;
    targetSpeed = 0;
}

void MotionController::setTargetSpeed(uint8_t speed)
{
    targetSpeed = speed;
}

void MotionController::forward()
{
    directionForward = true;
    motor.setDirection(true);
}

void MotionController::reverse()
{
    directionForward = false;
    motor.setDirection(false);
}

void MotionController::stop()
{
    targetSpeed = 0;
}

void MotionController::update()
{
    if (millis() - lastUpdate < updateTime)
        return;

    lastUpdate = millis();

    if (currentSpeed < targetSpeed)
    {
        currentSpeed += rampStep;

        if (currentSpeed > targetSpeed)
            currentSpeed = targetSpeed;
    }
    else if (currentSpeed > targetSpeed)
    {
        currentSpeed -= rampStep;

        if (currentSpeed < targetSpeed)
            currentSpeed = targetSpeed;
    }

    if (currentSpeed == 0)
    {
        motor.stop();
    }
    else
    {
        motor.setSpeed(currentSpeed);
    }
}

uint8_t MotionController::getTargetSpeed() const
{
    return targetSpeed;
}

uint8_t MotionController::getCurrentSpeed() const
{
    return currentSpeed;
}

bool MotionController::isRunning() const
{
    return currentSpeed > 0;
}

bool MotionController::isForward() const
{
    return directionForward;
}