#include "Display.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
#define SCREEN_ADDRESS 0x3C

Display::Display() 
: display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET) {}

bool Display::begin() {
    return display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS);
}

void Display::showSplashScreen() {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(15, 20);
    display.println("EBNode Starting...");
    display.display();
}

void Display::showWifiStatus(const String& ssid, bool connected, const String& ip) {
    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("Conectando Wi-Fi:");
    display.setCursor(0, 12);
    display.println(ssid);

    display.setCursor(0, 32);
    if (connected) {
        display.println("Status: Conectado!");
        display.setCursor(0, 48);
        display.print("IP: ");
        display.println(ip);
    } else {
        display.println("Status: Tentando...");
    }
    display.display();
}

void Display::showData(const SensorData& data, bool wifiConnected) {
    display.clearDisplay();

    // Cabeçalho com indicador Wi-Fi
    display.setTextSize(1);
    display.setCursor(10, 0);
    display.println("--- EBNODE ---");
    display.setCursor(110, 0);
    display.print(wifiConnected ? "W" : "X");
    display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

    // Temperatura
    display.setCursor(0, 18);
    display.print("Temp:     ");
    if (data.erro) {
        display.println("ERRO");
    } else {
        display.print(data.temperatura, 1);
        display.println(" C");
    }

    // Umidade
    display.setCursor(0, 32);
    display.print("Umidade:  ");
    if (data.erro) {
        display.println("ERRO");
    } else {
        display.print(data.umidade, 1);
        display.println(" %");
    }

    // Luminosidade
    display.setCursor(0, 46);
    display.print("Luz:      ");
    display.print(data.porcentagemLuz);
    display.println(" %");

    display.display();
}