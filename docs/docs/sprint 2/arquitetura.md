---
title: Arquitetura
sidebar_position: 3
slug: /arquitetura-hardware-sprint-2
---

# Conexões do Sistema de Hardware

![Arquitetura do Sistema de Hardware](/img/hardware-architecture-sprint-2.svg)

## Componentes

-   **ESP32-C3-Mini**: Microcontrolador com lógica de 3,3V, entrada de 5V (VBUS/VIN), Wi-Fi, Bluetooth e pinos GPIO.
-   **SX1278**: Módulo LoRa para comunicação de longa distância, usando SPI.
-   **Quectel L76**: Módulo GPS/GNSS para rastreamento de localização, usando UART.
-   **BME280**: Sensor ambiental (temperatura, umidade, pressão), usando I2C.
-   **BMI160**: Sensor de movimento de 6 eixos (acelerômetro, giroscópio), usando I2C.
-   **TP4056**: Carregador de bateria para célula LiPo 1S, fornecendo energia ao ESP32.
-   **Bateria LiPo 1S**: Bateria de célula única (3,0–4,2V) para alimentação do sistema.

## Detalhes das Conexões

### Conexões de Energia

-   **Bateria LiPo para TP4056**:

    -   BAT+ da bateria → BAT+ do TP4056.
    -   BAT- da bateria → BAT- do TP4056.

-   **TP4056 para ESP32-C3-Mini**:

    -   OUT+/BAT+ do TP4056 → 5V (VBUS/VIN) do ESP32.
    -   OUT-/BAT- do TP4056 → GND do ESP32.

-   **ESP32-C3-Mini para Componentes** (distribuição de 3,3V):

    -   3V3 do ESP32 → VCC do BME280.
    -   GND do ESP32 → GND do BME280.
    -   3V3 do ESP32 → VCC do BMI160.
    -   GND do ESP32 → GND do BMI160.
    -   3V3 do ESP32 → 3,3V do SX1278.
    -   GND do ESP32 → GND do SX1278.
    -   3V3 do ESP32 → VCC do Quectel L76.
    -   GND do ESP32 → GND do Quectel L76.

### Conexões de Dados

-   **BME280 (I2C)**:

    -   GPIO8 do ESP32 → SDA do BME280.
    -   GPIO9 do ESP32 → SCL do BME280.

-   **BMI160 (I2C, barramento compartilhado)**:

    -   GPIO8 do ESP32 → SDA do BMI160.
    -   GPIO9 do ESP32 → SCL do BMI160.

-   **SX1278 (SPI)**:

    -   GPIO5 do ESP32 → SCK do SX1278.
    -   GPIO6 do ESP32 → MOSI do SX1278.
    -   GPIO7 do ESP32 → MISO do SX1278.
    -   GPIO10 do ESP32 → NSS/CS do SX1278.
    -   GPIO1 do ESP32 → RESET do SX1278.
    -   GPIO0 do ESP32 → DIO0 (interrupção) do SX1278.

-   **Quectel L76 (UART)**:

    -   GPIO21 (TX) do ESP32 → RX do Quectel L76.
    -   GPIO20 (RX) do ESP32 → TX do Quectel L76.
