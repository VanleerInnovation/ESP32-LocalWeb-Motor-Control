#include <Arduino.h>

#include "Motor.h"
#include "MotionController.h"
#include "WifiManager.h"
#include "HttpServer.h"

Motor motor;
MotionController motion(motor);
WifiManager wifi;
HttpServerManager http(motion);

void setup()
{
    Serial.begin(115200);

    motor.begin();
    motion.begin();

    if (wifi.begin())
    {
        http.begin();
    }
}

void loop()
{
    motion.update();
    http.handleClient();
}