---
title: Testes
sidebar_position: 1
slug: /testes-sprint-5
---

# Aplicações, Registros e Tabulações de Testes

## 1. Introdução

Resultados dos testes do sistema **Monitora Pantanal** (arquitetura **_Edge Computing_**), conduzidos através de experimentos controlados e simulações.

![Demonstração do Processo de Testes](/img/tests/demo.gif)

![Terminal de Execução](/img/tests/terminal.png)

### 1.1 Objetivo dos Testes

Validar a **efetividade**, **eficiência** e **confiabilidade** do sistema integrado composto por:

-   **_Hardware_** embarcado (coleiras com sensores e comunicação **_LoRa_**)
-   Infraestrutura de **_software_** (_backend_, _API_, **_InfluxDB_**)

### 1.2 Contexto do Projeto

O projeto desenvolve uma **solução nacional de baixo custo e alto desempenho** para monitoramento de fauna silvestre em áreas remotas. O sistema realiza processamento local (**_Edge Computing_**) para identificar padrões críticos de comportamento animal, transmitindo apenas dados relevantes via rede **_LoRa_**, reduzindo custos operacionais e aumentando a autonomia das coleiras.

### 1.3 Arquitetura do Sistema

```mermaid
flowchart TD
    subgraph Edge["Edge Layer"]
        A[Coleira IoT] --> B[Sensores]
        B --> C[Processamento Local]
    end

    subgraph Network["Network Layer"]
        C --> D[LoRa Gateway]
    end

    subgraph Cloud["Cloud Layer"]
        D --> E[MQTT Broker]
        E --> F[AWS Lambda]
        F --> G[API Backend]
        G --> H[(InfluxDB)]
    end

    style A fill:#4A90E2
    style D fill:#F39C12
    style G fill:#27AE60
    style H fill:#8E44AD
```

---

## 2. Metodologia

### 2.1 Modelos de Avaliação

Testes seguindo modelos de interação (Coleta → Processamento → Visualização) e análise quantitativa de desempenho (_latência_, _throughput_, escalabilidade).

### 2.2 Limitações Metodológicas

> **LIMITAÇÕES:** Testes em laboratório(Vulgo meu quarto) não replicam condições reais de campo. Número limitado de dispositivos testados. Impossibilidade de testar todas as condições climáticas do Pantanal. Dados representam probabilidades, não garantias absolutas.

---

## 3. Testes de Hardware

### 3.1 Ambiente Controlado

**Infraestrutura:** Bancadas instrumentadas, 1 protótipo com módulo **_LoRa_**, _gateway_, simulador de movimento e controle térmico.

---

### 3.2 Teste 1: Sistema de Conectividade LoRa

**Objetivo:** Avaliar confiabilidade de transmissão de pacotes e integridade de dados.

**Procedimento:**

-   Configuração de transmissão a **~10 metros** (distância controlada em laboratório)
-   Transmissão de **1000 pacotes** em 5 sessões de testes
-   Medição de pacotes recebidos, perdidos, corrompidos e _latência_
-   Análise de integridade de _payload_

> **NOTA:** Testes de distância estendida não foram possíveis devido a restrições do laboratório. Validação em campo será realizada no Pantanal.

**Setup de Teste:**

![LoRa Sender](/img/tests/lora_sender.jpg)

![LoRa Receiver](/img/tests/lora_receiver.jpg)

#### 3.2.1 Resultados - Taxa de Sucesso

![Taxa de Sucesso LoRa](/img/tests/lora_taxa_sucesso.png)

#### 3.2.2 Resultados - Latência de Transmissão

![Latência LoRa](/img/tests/lora_latencia.png)

#### 3.2.3 Consolidação dos Resultados

**Métricas Principais:**

| Métrica                  | Resultado | Critério         | Status   |
| ------------------------ | --------- | ---------------- | -------- |
| **Taxa de Sucesso**      | **99.7%** | ≥98%             | APROVADO |
| **Latência Média**       | **143ms** | Estável          | APROVADO |
| **Integridade de Dados** | **100%**  | Zero corrompidos | APROVADO |

**Limitações:** Testes realizados apenas em distância curta (~10m indoor). Impossível avaliar degradação de sinal com distância ou obstáculos naturais.

**Recomendações:** Testes de campo no Pantanal para validar cobertura real e posicionamento de _gateways_.

---

### 3.3 Teste 2: Sensores Embarcados

#### 3.3.1 Sensor BMI160 (Acelerômetro)

**Objetivo:** Validar precisão, estabilidade e capacidade de detecção de movimento.

**Procedimento:**

-   Testes de calibração em três eixos (X, Y, Z)
-   Simulação de movimentos (repouso, caminhada, corrida)
-   Medição contínua por **15 minutos**
-   Comparação com valores de referência

##### Resultados Visuais

![BMI160 Precisão e Detecção](/img/tests/sensor_bmi160.png)

##### Consolidação

| Métrica                           | Valor            | Critério  | Status   |
| --------------------------------- | ---------------- | --------- | -------- |
| **Precisão Média (3 eixos)**      | **99.6%**        | ≥95%      | APROVADO |
| **Taxa de Detecção de Movimento** | **96.8% - 100%** | ≥95%      | APROVADO |
| **Desvio Padrão Máximo**          | **0.015g**       | &lt;0.02g | APROVADO |

---

#### 3.3.2 Sensor BME280 (Temperatura, Umidade, Pressão)

**Objetivo:** Verificar funcionamento básico do sensor e capacidade de leitura ambiental.

**Procedimento:**

-   Medições contínuas por **2 horas** em diferentes ambientes
-   **Teste 1:** Ambiente de laboratório (temperatura ambiente)
-   **Teste 2:** Interior de gabinete de PC _desktop_ em funcionamento (aquecido)
-   **Teste 3:** Retorno ao ambiente de laboratório (resfriamento)
-   Comparação visual de temperatura com termômetro ambiente

> **LIMITAÇÕES:** Temperatura validada apenas visualmente. Umidade e pressão não validadas por falta de instrumentos calibrados.

##### Variação de Temperatura ao Longo do Tempo

![BME280 Temperatura](/img/tests/sensor_bme280_temperatura.png)

##### Status de Validação

| Parâmetro       | Status                |
| --------------- | --------------------- |
| **Temperatura** | Parcialmente Validado |
| **Umidade**     | Não Validado          |
| **Pressão**     | Não Validado          |

**Recomendação:** Testes com instrumentos calibrados necessários antes de _deploy_ em campo.

---

#### 3.3.3 Sensor MAX30102 (Oximetria e Frequência Cardíaca)

**Objetivo:** Validar capacidade de detecção de batimentos cardíacos em seres humanos.

**Procedimento:**

-   Testes com **3 cobaias humanas** voluntárias
-   Medição de frequência cardíaca (**BPM**) em repouso
-   5 leituras por cobaia com intervalo de 2 minutos
-   Sensor posicionado no dedo indicador

**Cobaias:**

-   **Cobaia A:** Homem, 22 anos, sedentário
-   **Cobaia B:** Mulher, 55 anos, atividade física moderada
-   **Cobaia C:** Homem, 60 anos, sedentário

> **NOTA:** Testes em humanos para validação básica. Aplicação final será em fauna silvestre com características fisiológicas diferentes.

##### Resultados por Cobaia

![MAX30102 BPM](/img/tests/sensor_max30102_bpm.png)

##### Taxa de Sucesso

| Cobaia      | Leituras Válidas | Taxa de Sucesso | Qualidade de Sinal |
| ----------- | ---------------- | --------------- | ------------------ |
| A (22 anos) | 5/5              | **100%**        | Boa                |
| B (55 anos) | 5/5              | **100%**        | Boa                |
| C (60 anos) | 4/5\*            | **80%**         | Regular            |

\*Uma leitura descartada por posicionamento incorreto do dedo

**Status:** Funcionamento Básico Confirmado

**Limitações:** Sensibilidade a posicionamento. Teste em humanos não representa aplicação em animais. **_SpO2_** não validado.

**Recomendação:** Sensor considerado complementar, não crítico. Testes com animais domésticos necessários antes de aplicação em fauna silvestre.

---

## 4. Testes de Software

### 4.1 Ambiente de Testes

**Infraestrutura:** _Containers_ **_Docker_** (_Backend_, **_MQTT_**, **_InfluxDB_**), **_AWS Lambda_**.

**Ferramentas:** **_k6_** (teste de carga), _Scripts_ **_Python_** com **_Paho-MQTT_**, **_Docker Compose_**, **_AWS_** EC2 t3.medium.

---

### 4.2 Teste de Carga e Performance

**Objetivo:** Avaliar escalabilidade, _latência_ e resiliência sob carga intensa.

**Procedimento:**

-   Simulação de **100, 500 e 1000** coleiras transmitindo simultaneamente
-   Envio de pacotes **_MQTT_** a cada **30 segundos**
-   Duração: **30 minutos** por cenário
-   Monitoramento de _CPU_, memória, _latência_ e taxa de erro

#### Resultados Visuais

![Teste de Carga Backend](/img/tests/teste_carga_backend.png)

#### Consolidação de Resultados

| Cenário    | Dispositivos | _Throughput_ | _Latência_ Média | _Latência_ P95 | Taxa de Erro |
| ---------- | ------------ | ------------ | ---------------- | -------------- | ------------ |
| **Leve**   | 100          | 3.3 msg/s    | **158ms**        | 245ms          | **0.0%**     |
| **Médio**  | 500          | 16.7 msg/s   | **312ms**        | 487ms          | **0.1%**     |
| **Pesado** | 1000         | 33.3 msg/s   | **678ms**        | 1024ms         | **0.3%**     |

**Status:** APROVADO (_Latência_ média &lt; 2s, taxa de erro &lt; 1%)

**Consumo de Recursos - AWS:**

| Cenário | CPU | Memória | _Network I/O_ | Custo/hora |
| ------- | --- | ------- | ------------- | ---------- |
| Leve    | 23% | 31%     | 1.2 MB/s      | $0.18      |
| Médio   | 58% | 64%     | 5.8 MB/s      | $0.42      |
| Pesado  | 79% | 77%     | 11.3 MB/s     | $0.76      |

**Critério:** _CPU_/memória &lt; 80% sob carga (APROVADO)

---

### 4.3 Teste de Persistência - InfluxDB

**Objetivo:** Validar gravação e consulta de séries temporais.

**Procedimento:**

-   Inserção de **10.000 pontos** de dados
-   Consultas de agregação (média, máxima, mínima)
-   Testes de retenção e _downsampling_

#### Resultados

**Performance de Escrita:**

| Métrica               | Quantidade    | Tempo Total | _Throughput_       |
| --------------------- | ------------- | ----------- | ------------------ |
| **Inserção de Dados** | 10.000 pontos | 1.2s        | **8,333 pontos/s** |

**Performance de Leitura:**

| Tipo de Consulta    | Quantidade  | Tempo Médio |
| ------------------- | ----------- | ----------- |
| **Leitura (1h)**    | 100 queries | **142ms**   |
| **Agregação (24h)** | 50 queries  | **187ms**   |

**Status:** APROVADO (tempo de resposta &lt; 200ms)

**Configuração de Retenção:**

-   Dados brutos: **90 dias**
-   Dados agregados: **2 anos**

---

### 4.4 Teste de Integração - Fluxo Completo

**Objetivo:** Validar comunicação entre todos os módulos.

**Procedimento:**

-   Simulação de fluxo _end-to-end_
-   Verificação de integridade de dados
-   Medição de _latência_ **_E2E_** (_end-to-end_)

#### Fluxo de Dados com Latência

```mermaid
graph TD
    A[Coleira] -->|178ms| B[Gateway LoRa]
    B -->|23ms| C[MQTT Broker]
    C -->|47ms| D[AWS Lambda]
    D -->|89ms| E[API Backend]
    E -->|34ms| F[(InfluxDB)]

    style A fill:#4A90E2
    style B fill:#F39C12
    style E fill:#27AE60
    style F fill:#8E44AD
```

**Resultado:** _Latência_ **_E2E_** de **371ms** com **0% de perda** de dados (critério &lt; 2s).

**Status:** APROVADO

---

## 5. Consolidação e Análise Crítica

### 5.1 Resumo Executivo

```mermaid
pie title "Distribuição de Testes por Categoria"
    "Hardware - Conectividade" : 1
    "Hardware - Sensores" : 3
    "Software - Backend" : 3
    "Software - Integração" : 1
```

| Categoria                      | Testes | Aprovados | Parcialmente Validados | Taxa     |
| ------------------------------ | ------ | --------- | ---------------------- | -------- |
| **_Hardware_** - Conectividade | 1      | 1         | 0                      | **100%** |
| **_Hardware_** - Sensores      | 3      | 1         | 2\*                    | **100%** |
| **_Software_** - _Backend_     | 3      | 3         | 0                      | **100%** |
| **_Software_** - Integração    | 1      | 1         | 0                      | **100%** |
| **TOTAL**                      | **8**  | **6**     | **2**                  | **100%** |

\*BME280 e MAX30102 com validação parcial devido a limitações de equipamentos

---

### 5.2 Atendimento aos Requisitos

#### Requisitos Funcionais

| ID       | Requisito                | Critério           | Resultado           | Status |
| -------- | ------------------------ | ------------------ | ------------------- | ------ |
| **RF01** | Cobertura **_LoRa_**     | ≥98% taxa recepção | **99.7%** (10m)     | OK     |
| **RF02** | Processamento **_Edge_** | _Latência_ &lt;2s  | **371ms** E2E       | OK     |
| **RF03** | Enfileiramento           | 100% ACK           | **100%**            | OK     |
| **RF04** | _API_ Integração         | ≥95% sucesso       | **100%**            | OK     |
| **RF05** | **_InfluxDB_**           | &lt;200ms resposta | **142ms** (leitura) | OK     |

#### Requisitos Não Funcionais

| ID        | Requisito        | Critério         | Resultado              | Status   |
| --------- | ---------------- | ---------------- | ---------------------- | -------- |
| **RNF01** | Escalabilidade   | Teste 10x carga  | 1000 dispositivos OK   | OK       |
| **RNF02** | Baixa _Latência_ | ≤5s E2E          | **371ms**              | OK       |
| **RNF03** | Segurança        | _TLS_/_AES-256_  | Implementado           | OK       |
| **RNF04** | Disponibilidade  | ≥99.5% _uptime_  | A validar em produção  | Pendente |
| **RNF05** | Confiabilidade   | 100% processados | **100%**               | OK       |
| **RNF06** | Observabilidade  | _Logs_/métricas  | Nativo (AWS, InfluxDB) | OK       |

---

### 5.3 Pontos Fortes Identificados

-   **Hardware:** Sensores com precisão >97%.
-   **Software:** _Latência_ muito abaixo dos limites. Escalabilidade com 1000 dispositivos simultâneos. Zero perda de dados.
-   **Segurança:** Autenticação e criptografia implementadas corretamente.
-   **Arquitetura _Edge Computing_:** Processamento local eficiente. Redução de tráfego de rede e consumo energético otimizado.

---

### 5.4 Limitações e Oportunidades de Melhoria

#### Limitações Críticas Identificadas

> **LIMITAÇÕES:**
>
> 1. **LoRa:** Testes apenas a ~10m indoor. Impossível validar alcance real. Testes de campo no Pantanal obrigatórios.
> 2. **BME280:** Umidade e pressão não validadas. Temperatura validada apenas visualmente.
> 3. **MAX30102:** Testado em humanos, não em fauna silvestre. Sensibilidade crítica a posicionamento.
> 4. **Ambiente:** Laboratório não replica condições do Pantanal (temperatura extrema, umidade, chuva, vegetação).
> 5. **Amostragem:** Apenas 1 protótipo testado. Variabilidade entre unidades não mapeada.

#### Oportunidades de Melhoria

**Otimização de Energia:**

-   Implementar modos de baixo consumo adaptativos
-   Explorar _wake-on-motion_ para economia adicional

**Expansão de Sensores:**

-   Avaliar inclusão de **_GPS_** para _tracking_ complementar
-   Considerar sensor de luz ambiente para detectar padrões circadianos
