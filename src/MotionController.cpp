#include "MotionController.h"
#include "Config.h"

MotionController::MotionController(Motor& motor)
    : motor(motor)
{
}

void MotionController::begin()
{
    status.state = MotionState::Stopped;
    status.direction = Direction::Forward;
    status.running = false;
    status.fault = false;
    status.currentSpeed = 0;
    status.targetSpeed = DEFAULT_SPEED;

    motor.setDirection(true);
    motor.stop();
}

void MotionController::update()
{
    updateStateMachine();
    updateRamp();
    applyMotorOutputs();

    status.uptime = millis();

    static MotionState lastState = MotionState::Fault;

if (lastState != status.state)
{
    Serial.print("State -> ");

    switch (status.state)
    {
        case MotionState::Stopped:
            Serial.println("Stopped");
            break;

        case MotionState::Accelerating:
            Serial.println("Accelerating");
            break;

        case MotionState::Running:
            Serial.println("Running");
            break;

        case MotionState::Decelerating:
            Serial.println("Decelerating");
            break;

        case MotionState::ChangingDirection:
            Serial.println("ChangingDirection");
            break;

        default:
            break;
    }

    lastState = status.state;
}
}

void MotionController::forward()
{
    requestedDirection = Direction::Forward;

    if (status.direction != Direction::Forward)
    {
        enterState(MotionState::ChangingDirection);
    }
    else
    {
        status.targetSpeed = DEFAULT_SPEED;
    }
}

void MotionController::reverse()
{
    requestedDirection = Direction::Reverse;

    if (status.direction != Direction::Reverse)
    {
        enterState(MotionState::ChangingDirection);
    }
    else
    {
        status.targetSpeed = DEFAULT_SPEED;
    }
}

void MotionController::stop()
{
    status.targetSpeed = 0;

    enterState(MotionState::Decelerating);
}

void MotionController::setTargetSpeed(uint8_t speed)
{
    status.targetSpeed = speed;
}

void MotionController::enterState(MotionState newState)
{
    if (status.state == newState)
        return;

    status.state = newState;
    stateStartTime = millis();
}

void MotionController::updateStateMachine()
{
    switch (status.state)
    {
        case MotionState::Stopped:

            status.running = false;

            if (status.targetSpeed > 0)
            {
                enterState(MotionState::Accelerating);
            }

            break;

        case MotionState::Accelerating:

            status.running = true;

            if (status.currentSpeed >= status.targetSpeed)
            {
                enterState(MotionState::Running);
            }

            break;

        case MotionState::Running:

            if (status.targetSpeed == 0)
            {
                enterState(MotionState::Decelerating);
            }

            break;

        case MotionState::Decelerating:

            if (status.currentSpeed == 0)
            {
                enterState(MotionState::Stopped);
            }

            break;

        case MotionState::ChangingDirection:

            // First, command a stop.
            status.targetSpeed = 0;

            // Wait until we're stopped.
            if (status.currentSpeed == 0)
            {
                status.direction = requestedDirection;

                motor.setDirection(status.direction == Direction::Forward);

                status.targetSpeed = DEFAULT_SPEED;

                enterState(MotionState::Accelerating);
            }

            break;

        case MotionState::WaitingForReverse:

            break;

        case MotionState::Fault:

            break;
    }
}
void MotionController::updateRamp()
{
    if (millis() - lastRampUpdate < RAMP_INTERVAL_MS)
        return;

    lastRampUpdate = millis();

    if (status.currentSpeed < status.targetSpeed)
    {
        status.currentSpeed += RAMP_STEP;

        if (status.currentSpeed > status.targetSpeed)
            status.currentSpeed = status.targetSpeed;
    }
    else if (status.currentSpeed > status.targetSpeed)
    {
        status.currentSpeed -= RAMP_STEP;

        if (status.currentSpeed < status.targetSpeed)
            status.currentSpeed = status.targetSpeed;
    }
}

void MotionController::applyMotorOutputs()
{
    if (status.currentSpeed == 0)
    {
        motor.stop();
    }
    else
    {
        motor.setSpeed(status.currentSpeed);
    }
}

MotionStatus MotionController::getStatus() const
{
    return status;
}

MotionState MotionController::getState() const
{
    return status.state;
}

Direction MotionController::getDirection() const
{
    return status.direction;
}

bool MotionController::isRunning() const
{
    return status.running;
}

bool MotionController::isForward() const
{
    return status.direction == Direction::Forward;
}

uint8_t MotionController::getCurrentSpeed() const
{
    return status.currentSpeed;
}

uint8_t MotionController::getTargetSpeed() const
{
    return status.targetSpeed;
}