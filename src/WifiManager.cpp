#include <Arduino.h>
#include <WiFi.h>

#include "WifiManager.h"
#include "Config.h"

bool WifiManager::begin()
{
    Serial.println("Connecting to WiFi...");

    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    uint32_t start = millis();

    while (WiFi.status() != WL_CONNECTED)
    {
        Serial.print(".");
        delay(500);

        if (millis() - start > 30000)
        {
            Serial.println("\nConnection Failed");
            return false;
        }
    }

    Serial.println();
    Serial.println("Connected!");

    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());

    return true;
}