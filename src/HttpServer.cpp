#include "HttpServer.h"

#include <Arduino.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <WiFi.h>
#include <esp_system.h>

WebServer server(80);

// Constructor
HttpServerManager::HttpServerManager(MotionController& motion)
    : motion(motion)
{
}

void HttpServerManager::begin()
{
    if (!LittleFS.begin())
    {
        Serial.println("LittleFS Mount Failed");
        return;
    }

    // Homepage
    server.on("/", HTTP_GET, []()
    {
        File file = LittleFS.open("/index.html", "r");

        if (!file)
        {
            server.send(404, "text/plain", "index.html not found");
            return;
        }

        server.streamFile(file, "text/html");
        file.close();
    });

    // CSS
    server.on("/style.css", HTTP_GET, []()
    {
        File file = LittleFS.open("/style.css", "r");

        if (!file)
        {
            server.send(404, "text/plain", "style.css not found");
            return;
        }

        server.streamFile(file, "text/css");
        file.close();
    });

    // JavaScript
    server.on("/app.js", HTTP_GET, []()
    {
        File file = LittleFS.open("/app.js", "r");

        if (!file)
        {
            server.send(404, "text/plain", "app.js not found");
            return;
        }

        server.streamFile(file, "application/javascript");
        file.close();
    });

    // Speed
    server.on("/speed", HTTP_GET, [this]()
    {
        if (server.hasArg("value"))
        {
            speed = server.arg("value").toInt();

            Serial.print("Speed = ");
            Serial.println(speed);

            motion.setTargetSpeed(speed);
        }

        server.send(200, "text/plain", "OK");
    });

    // Forward
    server.on("/forward", HTTP_GET, [this]()
    {
        Serial.println("Forward");

        motion.forward();
        motion.setTargetSpeed(speed);

        server.send(200, "text/plain", "OK");
    });

    // Stop
    server.on("/stop", HTTP_GET, [this]()
    {
        Serial.println("Stop");

        motion.stop();

        server.send(200, "text/plain", "OK");
    });

    // Reverse
    server.on("/reverse", HTTP_GET, [this]()
    {
        Serial.println("Reverse");

        motion.reverse();
        motion.setTargetSpeed(speed);

        server.send(200, "text/plain", "OK");
    });

    // Ignore favicon
    server.on("/favicon.ico", HTTP_GET, []()
    {
        server.send(204);
    });

    // JSON Status
    server.on("/status", HTTP_GET, [this]()
    {
        String json = "{";

        json += "\"running\":";
        json += motion.isRunning() ? "true" : "false";

        json += ",\"direction\":\"";
        json += motion.isForward() ? "Forward" : "Reverse";
        json += "\"";

        json += ",\"targetSpeed\":";
        json += motion.getTargetSpeed();

        json += ",\"currentSpeed\":";
        json += motion.getCurrentSpeed();

        json += ",\"state\":\"";

        switch (motion.getState())
        {
            case MotionState::Stopped:
                json += "Stopped";
                break;

            case MotionState::Accelerating:
                json += "Accelerating";
                break;

            case MotionState::Running:
                json += "Running";
                break;

            case MotionState::Decelerating:
                json += "Decelerating";
                break;

            case MotionState::WaitingForReverse:
                json += "WaitingForReverse";
                break;

            case MotionState::ChangingDirection:
                json += "ChangingDirection";
                break;

            case MotionState::Fault:
                json += "Fault";
                break;
        }

        json += "\"";

        json += ",\"uptime\":";
        json += millis();

        json += ",\"heap\":";
        json += ESP.getFreeHeap();

        json += ",\"ip\":\"";
        json += WiFi.localIP().toString();
        json += "\"";

        json += ",\"rssi\":";
        json += WiFi.RSSI();
        json += ",\"firmware\":\"v0.6.0\"";

        json += ",\"build\":\"";
        json += __DATE__;
        json += " ";
        json += __TIME__;
        json += "\"";


        
        json += "}";

        server.send(200, "application/json", json);
    });

    // 404
    server.onNotFound([]()
    {
        server.send(404, "text/plain", "404 Not Found");
    });

    server.begin();

    Serial.println("HTTP Server Started");
}

void HttpServerManager::handleClient()
{
    server.handleClient();
}