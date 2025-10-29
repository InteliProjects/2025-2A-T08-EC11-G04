---
title: Arquitetura
sidebar_position: 3
slug: /arquitetura
---

## Descrição dos Blocos

![Arquitetura do Sistema](/img/architecture.svg)

### Camada IoT

**Torres LoRa**

-   Torres de comunicação LoRa que recebem dados das coleiras
-   Responsáveis pela cobertura de área e conectividade com os dispositivos IoT
-   Atuam como pontos de coleta primária dos dados dos sensores

**Microserviço consumidor de dados IOT**

-   Gateway serverless que processa dados recebidos das torres LoRa
-   Realiza validação inicial e formatação dos dados
-   Primeira camada de processamento antes do envio para a nuvem

### Camada Cloud

**Qstash**

-   Sistema de filas para processamento assíncrono
-   Gerencia o fluxo controlado de dados dos sensores
-   Garante entrega confiável e evita sobrecarga do sistema

**API (Next.js)**

-   Interface de programação que gerencia operações do sistema
-   Processa dados vindos das filas
-   Coordena armazenamento nos bancos de dados

**Dashboard (Next.js)**

-   Interface web para visualização e gestão dos dados
-   Permite monitoramento em tempo real das coleiras
-   Fornece relatórios e alertas aos usuários

**Postgres**

-   Banco de dados relacional para dados estruturados como metadados
-   Armazena informações de usuários, animais e configurações
-   Gerencia dados de relacionamento e registros

**InfluxDB**

-   Banco de dados temporal para séries temporais
-   Armazena dados de sensores e métricas históricas
-   Otimizado para consultas analíticas dentro da dashboards

## Interações entre os Blocos

**Coleta de Dados**

-   Torres LoRa → IOT Data Receiver: Envio dos dados coletados dos sensores das coleiras

**Processamento Assíncrono**

-   IOT Data Receiver → Qstash: Enfileiramento dos dados para processamento controlado

**Consumo Controlado**

-   Qstash → API: Entrega gerenciada dos dados para evitar sobrecarga

**Armazenamento Dual**

-   API → InfluxDB: Armazenamento de dados analíticos e séries temporais
-   API → Postgres: Armazenamento de dados relacionais e configurações

**Visualização**

-   Dashboard → API: Requisições de dados para apresentação ao usuário
-   Usuário/Serviços -> API: Consumo da API interna para outros serviços terceiros

## Tecnologias Propostas

### IoT Data Receiver

**Cloudflare Workers**

-   Plataforma serverless com edge computing global
-   Oferece baixa latência e processamento próximo às torres
-   Gerenciamento de infraestrutura simplificado

### Sistema de Filas

**Qstash (Upstash)**

-   Sistema de filas HTTP serverless
-   Facil integração e uso, com SDK em TypeScript
-   Entrega garantida com retry automático e DLQ(Dead-Letter Queue)

### Aplicação Principal

**Next.js**

-   Framework full-stack React para frontend e backend
-   Desenvolvimento rápido, com testes e deploy simplificados na vercel
-   TypeScript > JavaScript

### Banco Relacional

**PostgreSQL com Prisma**

-   PostgreSQL para dados relacionais robustos
-   Prisma como ORM para type-safety e produtividade
-   Suporte nativo ao Next.js e TypeScript

### Banco Temporal

**InfluxDB**

-   Especializado em séries temporais e dados de sensores
-   Query language otimizada para análises temporais
-   Compressão eficiente para grandes volumes de dados

### Plataforma de Deploy

**Vercel**

-   Integração nativa com Next.js
-   Deploy automático e CDN global
-   Serverless, que faz muito sentido para uma aplicação com escalabilidade dinâmica

### Conectividade IoT

**LoRa**

-   Protocolo de baixo consumo e longo alcance
-   Ideal para dispositivos IoT distribuídos geograficamente
-   Uso simples e comum no mercado

## Por quê?

**Cloudflare Workers**: Edge computing reduz latência crítica para dados de sensores em tempo real

**Qstash**: Desacopla processamento permitindo que picos de dados não sobrecarreguem o sistema

**Next.js**: Unifica desenvolvimento frontend/backend simplificando arquitetura e manutenção

**PostgreSQL + Prisma**: Combinação madura para dados relacionais com type-safety

**InfluxDB**: Especialização em séries temporais oferece desempenho superior para dados de sensores

**LoRa**: Balance ideal entre alcance, consumo energético e penetração para coleiras IoT

Assim, o foco da arquitetura é uma solução auto-escalável e eficiente com confiabilidadem facilidade de desenvolvimento e manutenção.
