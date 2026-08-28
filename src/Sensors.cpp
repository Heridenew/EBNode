#include "Sensors.h"

Sensors::Sensors(uint8_t dhtPin, uint8_t ldrPin) 
    : dhtPin(dhtPin), ldrPin(ldrPin), dht(dhtPin, DHT11) {}

void Sensors::begin() {
    dht.begin();
    pinMode(ldrPin, INPUT);
}

SensorData Sensors::read() {
    SensorData data;
    data.temperatura = dht.readTemperature();
    data.umidade = dht.readHumidity();
    
    int valorLDR = analogRead(ldrPin);
    int luz = map(valorLDR, 4095, 0, 0, 100);
    data.porcentagemLuz = constrain(luz, 0, 100);

    data.erro = isnan(data.temperatura) || isnan(data.umidade);
    return data;
}