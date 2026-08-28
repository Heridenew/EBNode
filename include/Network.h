#ifndef NETWORK_H
#define NETWORK_H

#include <WiFi.h>

class Network {
private:
    const char* ssid;
    const char* password;

public:
    Network(const char* ssid, const char* password);
    void begin();
    bool isConnected();
    String getIP();
};

#endif