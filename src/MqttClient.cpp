#include "MqttClient.h"

MqttClient::MqttClient(const char* broker, int port, const char* topic)
    : broker(broker), port(port), topic(topic), client(espClient) {}

void MqttClient::setup() {
    client.setServer(broker, port);
}

void MqttClient::reconnect() {
    while (!client.connected()) {
        Serial.print("[MQTT] Tentando conectar ao broker: ");
        Serial.println(broker);
        
        String clientId = "EBNode-";
        clientId += String(random(0xffff), HEX);

        if (client.connect(clientId.c_str())) {
            Serial.println("[MQTT] Conectado com sucesso!");
        } else {
            Serial.print("[MQTT] Falha, rc=");
            Serial.print(client.state());
            Serial.println(" Tentando novamente em 5s...");
            delay(5000);
        }
    }
}

void MqttClient::loop() {
    if (!client.connected()) {
        reconnect();
    }
    client.loop();
}

bool MqttClient::publishData(const SensorData& data) {
    if (!client.connected()) return false;

    // Monta o JSON com os dados do nó
    JsonDocument doc;
    doc["node_id"] = "ebnode_01";
    doc["temperature"] = data.temperatura;
    doc["humidity"] = data.umidade;
    doc["light_pct"] = data.porcentagemLuz;

    char jsonBuffer[256];
    serializeJson(doc, jsonBuffer);

    Serial.print("[MQTT] Publicando no tópico '");
    Serial.print(topic);
    Serial.print("': ");
    Serial.println(jsonBuffer);

    return client.publish(topic, jsonBuffer);
}