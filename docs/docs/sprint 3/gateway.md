---
title: Gateway
sidebar_position: 3
slug: /gateway-sprint-3
---

# Gateway

## Introdução

Dada a coleta de dados que será feita pelo hardware da solução, é preciso fazer um sistema capaz de capturar os dados, processar eles e enviar para um banco de dados da melhor forma possível.

Assim, é preciso criar uma simulação da coleta de dados de telemetria, processá-los em tempo real na nuvem e armazená-los de forma eficiente para futuras análises, para que, futuramente, o sistema esteja pronto para ser testado no dispositivo real.

## Componentes Utilizados

Para desenvolver esta solução, foram precisos os seguintes componentes:

* **Nuvem AWS**:
    * AWS IoT Core: Para ingestão de dados via MQTT.
    * AWS Lambda: Para processamento dos dados.
    * Amazon CloudWatch: Para logging e depuração da função Lambda.
* **Banco de Dados**:
    * InfluxDB Cloud: Banco de dados de série temporal.
* **Simulador de Dispositivo**:
    * MQTTX: Cliente MQTT para simular o envio de dados do dispositivo.

## Arquitetura da Solução

O fluxo de dados segue os seguintes passos:

`Simulador (MQTTX)` -> `AWS IoT Core (Broker MQTT)` -> `AWS Lambda (Processamento)` -> `InfluxDB Cloud (Armazenamento)`

1.  **Simulador**: Envia os dados de telemetria em formato JSON para um tópico MQTT.
2.  **AWS IoT Core**: Recebe a mensagem MQTT. Uma Regra (IoT Rule) é acionada ao receber a mensagem no tópico especificado.
3.  **AWS Lambda**: A Regra do IoT Core invoca uma função Lambda. O código em Python da função processa o JSON, formata os dados e os insere no InfluxDB.
4.  **InfluxDB Cloud**: Armazena os dados de série temporal, que podem ser consultados e visualizados.

É preciso destacar que este projeto foi desenvolvido no AWS Academy Learner Lab, um ambiente de estudos temporário. Para que novos dados sejam recebidos e processados, a sessão do AWS Lab precisa estar ativa. Além disso, os dados já salvos no InfluxDB Cloud permanecem lá, mesmo com o Lab desligado, pois o InfluxDB é um serviço externo.

![Banco de Dados](/img/influxdb.png)

No InfluxDB, é possível ver os dados que foram enviados pelo simulador. Estes dados são exibidos numa tabela, e são ordenados de forma temporal.

## Conclusão

Dessa forma, é possível criar e configurar toda a arquitetura da transmissão de dados do hardware, para que o sistema funcione de maneira correta não só nas simulações mas também nos envios de dados reais da coleira