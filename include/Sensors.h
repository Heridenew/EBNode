#ifndef SENSORS_H
#define SENSORS_H

#include <DHT.h>

// Estrutura para transportar os dados lidos
struct SensorData {
    float temperatura;
    float umidade;
    int porcentagemLuz;
    bool erro;
};

class Sensors {
private:
    uint8_t dhtPin;
    uint8_t ldrPin;
    DHT dht;

public:
    Sensors(uint8_t dhtPin, uint8_t ldrPin);
    void begin();
    SensorData read();
};

#endif 