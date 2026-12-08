#include "Motor.h"
#include "Config.h"

void Motor::begin()
{
    pinMode(REN_PIN, OUTPUT);
    pinMode(LEN_PIN, OUTPUT);

    digitalWrite(REN_PIN, HIGH);
    digitalWrite(LEN_PIN, HIGH);

    ledcSetup(RPWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
    ledcSetup(LPWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);

    ledcAttachPin(RPWM_PIN, RPWM_CHANNEL);
    ledcAttachPin(LPWM_PIN, LPWM_CHANNEL);

    stop();
}

void Motor::setDirection(bool forward)
{
    forwardDirection = forward;
}

void Motor::setSpeed(uint8_t speed)
{
    currentSpeed = speed;

    if (forwardDirection)
    {
        ledcWrite(LPWM_CHANNEL, 0);
        ledcWrite(RPWM_CHANNEL, currentSpeed);
    }
    else
    {
        ledcWrite(RPWM_CHANNEL, 0);
        ledcWrite(LPWM_CHANNEL, currentSpeed);
    }
}

void Motor::stop()
{
    currentSpeed = 0;

    ledcWrite(RPWM_CHANNEL, 0);
    ledcWrite(LPWM_CHANNEL, 0);
}

bool Motor::isForward() const
{
    return forwardDirection;
}

uint8_t Motor::getSpeed() const
{
    return currentSpeed;
}