#include "Network.h"

Network::Network(const char* ssid, const char* password) 
    : ssid(ssid), password(password) {}

void Network::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.begin(ssid, password);
    Serial.print("Conectando ao Wi-Fi '");
    Serial.print(ssid);
    Serial.println("'...");
}

bool Network::isConnected() {
    return WiFi.status() == WL_CONNECTED;
}

String Network::getIP() {
    if (isConnected()) {
        return WiFi.localIP().toString();
    }
    return "Desconectado";
}