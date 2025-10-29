---
title: Requisitos
sidebar_position: 1
slug: /requisitos
---

# Requisitos do Sistema – Projeto Monitora Pantanal (Edge Computing)

## 1. Introdução

O projeto **Monitora Pantanal** tem como objetivo desenvolver uma solução embarcada de GPS-telemetria com **arquitetura em Edge Computing** para monitoramento inteligente da fauna silvestre em áreas remotas, com foco inicial no bioma Pantanal. A solução realiza o **processamento local** dos dados coletados pelas coleiras inteligentes, identificando comportamentos críticos, como deslocamentos atípicos ou aproximação de áreas de risco, e transmitindo apenas informações relevantes via rede LoRa para o servidor central.
Essa abordagem reduz a dependência de conectividade constante, diminui custos de comunicação e aumenta a autonomia operacional, contribuindo para a **conservação da biodiversidade** e para o avanço tecnológico nacional em monitoramento de fauna.

---

## 1. Requisitos Funcionais

| ID   | Requisito Funcional      | Descrição                                                                                                          | Critério de Avaliação                                                       |
| ---- | ------------------------ | ------------------------------------------------------------------------------------------------------------------ | --------------------------------------------------------------------------- |
| RF01 | Coleta de Dados IoT      | As torres LoRa devem receber dados das coleiras, garantindo cobertura e conectividade.                             | Cobertura ≥ 95% da área definida e taxa de recepção de pacotes ≥ 98%.       |
| RF02 | Processamento Edge       | O microserviço consumidor (IoT Data Receiver) deve validar e formatar dados próximos à origem, reduzindo latência. | Processamento com latência < 2s após recepção.                              |
| RF03 | Enfileiramento de Dados  | O Qstash deve enfileirar dados para processamento assíncrono, garantindo entrega e evitando sobrecarga.            | 100% dos pacotes recebidos com registro de confirmação (ACK).               |
| RF04 | API de Integração        | A API (Next.js) deve consumir dados do Qstash, processá-los e coordenar seu armazenamento.                         | Taxa de sucesso ≥ 95% nas requisições de dados.                             |
| RF05 | Armazenamento Temporal   | O InfluxDB deve armazenar séries temporais de dados de sensores.                                                   | Dados gravados e consultáveis com tempo de resposta < 200 ms.               |
| RF06 | Armazenamento Relacional | O PostgreSQL deve armazenar dados estruturados (usuários, animais, configurações).                                 | Integridade referencial mantida em 100% das transações.                     |
| RF07 | Dashboard Interativo     | A interface (Next.js) deve exibir dados em tempo real e gerar relatórios/alertas.                                  | Atualização em tempo real com atraso máximo de 5s.                          |
| RF08 | Acesso de Terceiros      | A API deve permitir consumo seguro por serviços externos autorizados.                                              | Autenticação e autorização obrigatórias para 100% das requisições externas. |

---

## 2. Requisitos Não Funcionais

| ID    | Requisito Não Funcional   | Descrição                                                                                              | Critério de Acompanhamento                                                   |
| ----- | ------------------------- | ------------------------------------------------------------------------------------------------------ | ---------------------------------------------------------------------------- |
| RNF01 | Escalabilidade Automática | O sistema deve ser capaz de lidar com aumento repentino no número de dispositivos.                     | Testes de carga demonstrando aumento de 10x sem perda de desempenho crítico. |
| RNF02 | Baixa Latência            | Processamento e entrega de dados devem ocorrer rapidamente para suporte a monitoramento em tempo real. | Latência total ≤ 5s entre coleta e exibição no dashboard.                    |
| RNF03 | Segurança                 | Garantir que dados sejam transmitidos e armazenados com criptografia.                                  | TLS 1.3 em todas as transmissões e AES-256 no armazenamento.                 |
| RNF04 | Alta Disponibilidade      | O sistema deve manter funcionamento mesmo em caso de falhas parciais.                                  | Uptime ≥ 99,5% mensal.                                                       |
| RNF05 | Confiabilidade na Entrega | O Qstash deve garantir retries automáticos e DLQ para pacotes não entregues.                           | 100% dos pacotes processados ou registrados em DLQ.                          |
| RNF06 | Observabilidade           | Monitoramento e logging devem estar ativos em todos os blocos.                                         | Dashboard de métricas com logs centralizados e alertas automáticos.          |
| RNF07 | Manutenibilidade          | Código e arquitetura devem permitir atualizações modulares.                                            | Tempo máximo de implementação de novas features ≤ 2 dias.                    |
| RNF08 | Interoperabilidade        | O sistema deve poder integrar-se a outros serviços de análise ou APIs ambientais.                      | Teste de integração com pelo menos um sistema externo validado.              |

---

## Conclusão

Com a implementação dos requisitos funcionais e não funcionais descritos, o sistema estará preparado para operar de forma eficiente em ambientes distribuídos e desafiadores, garantindo segurança, disponibilidade e precisão no monitoramento. Essa abordagem fortalece o objetivo do projeto em oferecer uma solução inovadora, sustentável e de fácil manutenção, alinhada às necessidades de expansão e integração futura com outros serviços e biomas.
