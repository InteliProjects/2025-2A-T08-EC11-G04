# Relatório de Validação de Componentes

Este documento descreve os testes realizados para validar o funcionamento dos módulos utilizados no projeto, garantindo a integridade elétrica, de comunicação e de funcionamento esperado de cada componente.

---

## 1. ESP32-C3-Mini
**Descrição:** Microcontrolador principal, responsável pelo controle, comunicação e processamento do sistema.

**Teste realizado:**
- Upload de firmware via USB.
- Comunicação serial (UART) para debug.
- Piscar LED interno para validar GPIO.

**Resultado:** ✅ ESP32 inicializou corretamente, aceitou upload do firmware e respondeu via monitor serial.

---

## 2. SX1278 (LoRa)
**Descrição:** Módulo de comunicação LoRa via interface SPI.

**Teste realizado:**
- Inicialização da biblioteca LoRa no ESP32.
- Envio de pacotes de teste para outro módulo LoRa.
- Recepção de pacotes de retorno.

**Resultado:** ✅ Comunicação LoRa estabelecida com sucesso, pacote recebido conforme esperado.

---

## 3. Quectel L76 (GPS/GNSS)
**Descrição:** Módulo de rastreamento de localização, interface UART.

**Teste realizado:**
- Configuração da UART no ESP32 (GPIO20/21).
- Leitura das mensagens NMEA ($GPGGA, $GPRMC).
- Validação do fix de satélite e coordenadas obtidas.

**Resultado:** ✅ Módulo GPS inicializou corretamente e forneceu latitude/longitude válidas após fix.

---

## 4. BME280 (Sensor Ambiental)
**Descrição:** Sensor de temperatura, umidade e pressão, comunicação via I2C.

**Teste realizado:**
- Verificação de endereço I2C via scanner.
- Leitura periódica de valores.
- Comparação com valores de referência ambiental.

**Resultado:** ✅ Sensor respondeu no barramento I2C, dados coerentes de temperatura, umidade e pressão.

---

## 5. BMI160 (IMU - Acelerômetro e Giroscópio)
**Descrição:** Sensor de movimento de 6 eixos via I2C.

**Teste realizado:**
- Detecção de endereço I2C.
- Leitura de valores de aceleração e giroscópio.
- Movimentação manual para observar variação nos eixos.

**Resultado:** ✅ Sensor respondeu corretamente, valores variaram conforme movimentação.

---

## 6. TP4056 (Carregador LiPo)
**Descrição:** Circuito de carregamento para célula LiPo 1S.

**Teste realizado:**
- Conexão da bateria ao módulo.
- Monitoramento da corrente de carga e tensão.
- LED indicador de carregamento acendeu e mudou para "full" após carga completa.

**Resultado:** ✅ Carregamento ocorreu normalmente, com proteção de sobrecarga e indicação por LED.

---

## 7. Bateria LiPo 1S
**Descrição:** Fonte de energia do sistema.

**Teste realizado:**
- Medição da tensão inicial (~3,7V).
- Alimentação do ESP32 via TP4056.
- Teste de autonomia em operação.

**Resultado:** ✅ Bateria forneceu energia estável, tensão dentro da faixa de operação (3,0–4,2V).

---

# Conclusão
Todos os módulos foram testados individualmente e apresentaram funcionamento adequado. O sistema está apto para integração completa.
