#ifndef HTTP_SERVER_H
#define HTTP_SERVER_H

#include "MotionController.h"

class HttpServerManager
{
public:
    HttpServerManager(MotionController& motion);

    void begin();
    void handleClient();

private:
    MotionController& motion;
    uint8_t speed = 180;
};

#endif