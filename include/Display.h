#ifndef DISPLAY_H
#define DISPLAY_H

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "Sensors.h"

class Display {
private:
    Adafruit_SSD1306 display;

public:
    Display();
    bool begin();
    void showSplashScreen();
    void showWifiStatus(const String& ssid, bool connected, const String& ip);
    void showData(const SensorData& data, bool wifiConnected);
};

#endif 