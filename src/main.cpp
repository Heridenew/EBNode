#include <Arduino.h>
#include "Sensors.h"
#include "Display.h"
#include "Network.h"
#include "MqttClient.h"

#define DHT_PIN 4
#define LDR_PIN 34

// Configurações da Rede e Broker
const char* WIFI_SSID = "SUAREDE";
const char* WIFI_PASS = "SUASENHA"; 

const char* MQTT_BROKER = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;
const char* MQTT_TOPIC  = "ebnode/telemetry";

Sensors sensors(DHT_PIN, LDR_PIN);
Display display;
Network network(WIFI_SSID, WIFI_PASS);
MqttClient mqtt(MQTT_BROKER, MQTT_PORT, MQTT_TOPIC);

unsigned long lastPublish = 0;

void setup() {
    Serial.begin(115200);
    delay(1000);

    Serial.println("==================================");
    Serial.println("   EBNode - Wi-Fi + MQTT (JSON)   ");
    Serial.println("==================================");

    sensors.begin();

    if (!display.begin()) {
        Serial.println("[ERRO] Falha ao inicializar o Display OLED!");
        for (;;);
    }

    display.showSplashScreen();
    delay(1500);

    // Wi-Fi
    network.begin();
    int tentativas = 0;
    while (!network.isConnected() && tentativas < 20) {
        display.showWifiStatus(WIFI_SSID, false, "");
        delay(500);
        tentativas++;
    }

    if (network.isConnected()) {
        Serial.print("[Wi-Fi] Conectado! IP: ");
        Serial.println(network.getIP());
        display.showWifiStatus(WIFI_SSID, true, network.getIP());
        delay(2000);
        
        // Inicializa cliente MQTT
        mqtt.setup();
    } else {
        Serial.println("[Wi-Fi] Falha na conexao.");
    }
}

void loop() {
    if (network.isConnected()) {
        mqtt.loop();
    }

    // Publica e atualiza a tela a cada 5 segundos
    if (millis() - lastPublish > 5000) {
        lastPublish = millis();

        SensorData data = sensors.read();
        bool wifiOk = network.isConnected();

        if (!data.erro) {
            Serial.print("Temp: "); Serial.print(data.temperatura, 1);
            Serial.print(" C | Umid: "); Serial.print(data.umidade, 1);
            Serial.print(" % | Luz: "); Serial.print(data.porcentagemLuz); Serial.println("%");

            if (wifiOk) {
                mqtt.publishData(data);
            }
        }

        display.showData(data, wifiOk);
    }
}