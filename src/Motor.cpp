#include "Motor.h"
#include "Config.h"

void Motor::begin()
{
    pinMode(REN_PIN, OUTPUT);
    pinMode(LEN_PIN, OUTPUT);

    digitalWrite(REN_PIN, HIGH);
    digitalWrite(LEN_PIN, HIGH);

    // Configure PWM channels
    ledcSetup(RPWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);
    ledcSetup(LPWM_CHANNEL, PWM_FREQ, PWM_RESOLUTION);

    // Attach pins to channels
    ledcAttachPin(RPWM_PIN, RPWM_CHANNEL);
    ledcAttachPin(LPWM_PIN, LPWM_CHANNEL);

    stop();
}

void Motor::setDirection(bool forward)
{
    currentDirection = forward;
}

void Motor::setSpeed(uint8_t speed)
{
    currentSpeed = speed;

    if (currentDirection)
    {
        ledcWrite(LPWM_CHANNEL, 0);
        ledcWrite(RPWM_CHANNEL, speed);
    }
    else
    {
        ledcWrite(RPWM_CHANNEL, 0);
        ledcWrite(LPWM_CHANNEL, speed);
    }
}

void Motor::forward(uint8_t speed)
{
    setDirection(true);
    setSpeed(speed);
}

void Motor::reverse(uint8_t speed)
{
    setDirection(false);
    setSpeed(speed);
}

void Motor::stop()
{
    currentSpeed = 0;

    ledcWrite(RPWM_CHANNEL, 0);
    ledcWrite(LPWM_CHANNEL, 0);
}