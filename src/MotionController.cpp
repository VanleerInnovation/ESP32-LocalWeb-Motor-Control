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
    status.enabled = false;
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
    status.enabled = true;

    if (status.direction != Direction::Forward)
    {
        enterState(MotionState::ChangingDirection);
    }
}

void MotionController::reverse()
{
    requestedDirection = Direction::Reverse;
    status.enabled = true;

    if (status.direction != Direction::Reverse)
    {
        enterState(MotionState::ChangingDirection);
    }
}

void MotionController::stop()
{
    status.enabled = false;
    enterState(MotionState::Decelerating);
}

void MotionController::setTargetSpeed(uint8_t speed)
{
    if (speed == 0)
    {
        status.targetSpeed = 0;
    }
    else if (speed < MIN_RUNNING_SPEED)
    {
        status.targetSpeed = MIN_RUNNING_SPEED;
    }
    else
    {
        status.targetSpeed = speed;
    }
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

            if (status.enabled)
            {
                if (status.direction != requestedDirection)
                {
                    enterState(MotionState::ChangingDirection);
                }
                else
                {
                    enterState(MotionState::Accelerating);
                }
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

            if (!status.enabled)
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

            // Wait until we're stopped.
            if (status.currentSpeed == 0)
            {
                status.direction = requestedDirection;

                motor.setDirection(status.direction == Direction::Forward);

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

    uint8_t desiredSpeed = 0;

    switch (status.state)
    {
        case MotionState::Accelerating:
        case MotionState::Running:
            desiredSpeed = status.targetSpeed;
            break;

        case MotionState::Decelerating:
        case MotionState::ChangingDirection:
        case MotionState::Stopped:
        case MotionState::WaitingForReverse:
        case MotionState::Fault:
        default:
            desiredSpeed = 0;
            break;
    }

    if (status.currentSpeed < desiredSpeed)
    {
        status.currentSpeed += RAMP_STEP;

        if (status.currentSpeed > desiredSpeed)
            status.currentSpeed = desiredSpeed;
    }
    else if (status.currentSpeed > desiredSpeed)
    {
        status.currentSpeed -= RAMP_STEP;

        if (status.currentSpeed < desiredSpeed)
            status.currentSpeed = desiredSpeed;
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