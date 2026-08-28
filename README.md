# EBNode — ESP32 Sensor Node

O **EBNode** é um nó sensor IoT embarcado baseado no microcontrolador ESP32. O sistema realiza a leitura periódica de variáveis ambientais (temperatura, umidade e luminosidade), apresenta os dados em tempo real em uma interface local OLED via barramento I²C e transmite as métricas encapsuladas em JSON via MQTT sob a pilha de rede Wi-Fi.

Projeto desenvolvido com arquitetura C++ modularizada e gerenciamento de dependências via PlatformIO.

---

## Arquitetura do Sistema

```text
 ┌──────────────┐
 │    DHT11     ├─(GPIO 4)───┐
 └──────────────┘            │
 ┌──────────────┐            ▼           ┌─────────────────┐                 ┌───────────┐ 
 │  LDR Module  ├─(GPIO 34)──┼──────────►│  ESP32 DevKit   ├─(I2C / 21,22)─► │ OLED 0.96"│
 └──────────────┘            │           └────────┬────────┘                 └───────────┘
                             │                    │ (Wi-Fi 802.11 b/g/n)
                             │                    ▼
                             │           ┌─────────────────┐
                             └──────────►│ Broker MQTT     │
                                         │ (HiveMQ / JSON) │
                                         └─────────────────┘

```

## Ferramentas

* **Linguagem:** C++ (Arduino Framework)
* **IDE:** VS Code + PlatformIO
* **Microcontrolador:** ESP32 (Xtensa Dual-Core 32-bit LX6)
* **Protocolos de Comunicação:** I²C, Wi-Fi 802.11 b/g/n, MQTT
* **Bibliotecas:** Adafruit SSD1306, Adafruit GFX, Adafruit DHT, PubSubClient, ArduinoJson

## Mapeamento dos Pinos
| Componente | Função / Sinal | Pino ESP32 | Alimentação |
| :--- | :--- | :--- | :--- |
| **DHT11** | Dados (Data Signal) | GPIO 04 | 3.3V / GND |
| **LDR Módulo** | Saída Analógica (AO) | GPIO 34 (ADC1_CH6) | 3.3V / GND |
| **OLED 0.96"** | Serial Clock (SCL) | GPIO 22 | 3.3V / GND |
| **OLED 0.96"** | Serial Data (SDA) | GPIO 21 | 3.3V / GND |

> **Nota de Hardware:** O LDR foi alocado no bloco **ADC1** (GPIO 34) para evitar conflitos de leitura analógica durante o funcionamento simultâneo do rádio Wi-Fi da ESP32.

## Estrutura do Projeto

```text
EBNode/
├── include/
│   ├── Sensors.h       // Interface de abstração do DHT11 e LDR
│   ├── Display.h       // Interface do display OLED SSD1306
│   ├── Network.h       // Gerenciador da pilha Wi-Fi
│   └── MqttClient.h    // Cliente MQTT e serialização JSON
├── src/
│   ├── Sensors.cpp
│   ├── Display.cpp
│   ├── Network.cpp
│   ├── MqttClient.cpp
│   └── main.cpp        // Loop principal
├── platformio.ini      // Configuração de dependências e ambiente
└── README.md

```

## Formato da Telemetria

As mensagens são publicadas no tópico `ebnode/telemetry` a cada 5 segundos com a seguinte estrutura:

```json
{
  "node_id": "ebnode_01",
  "temperature": 28.2,
  "humidity": 75,
  "light_pct": 36
}
```

## Como Executar o Projeto

### Pré-requisitos

Antes de executar o projeto, certifique-se de ter:

* **VS Code** com a extensão **PlatformIO IDE** instalada.
* **Regras udev do PlatformIO** configuradas no Linux.
* Uma placa **ESP32** conectada ao computador.

### Passos

#### 1. Clone o repositório

```bash
git clone https://github.com/SEU_USUARIO/EBNode.git
cd EBNode
```

#### 2. Configure as credenciais Wi-Fi

Abra o arquivo `src/main.cpp` e informe os dados da sua rede:

```cpp
const char* WIFI_SSID = "SUA_REDE";
const char* WIFI_PASS = "SUA_SENHA";
```

#### 3. Compile e faça o upload para a placa

Com a ESP32 conectada ao computador, execute:

```bash
pio run --target upload
```

#### 4. Monitore a transmissão dos dados

Para visualizar as informações enviadas pela ESP32 através do terminal:

```bash
pio device monitor
```

> **Dica:** caso seja necessário especificar a velocidade da comunicação serial, utilize:
>
> ```bash
> pio device monitor -b 115200
> ```

---
