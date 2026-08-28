#ifndef MQTT_CLIENT_H
#define MQTT_CLIENT_H

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "Sensors.h"

class MqttClient {
private:
    WiFiClient espClient;
    PubSubClient client;
    const char* broker;
    int port;
    const char* topic;

public:
    MqttClient(const char* broker, int port, const char* topic);
    void setup();
    void reconnect();
    void loop();
    bool publishData(const SensorData& data);
};

#endif 