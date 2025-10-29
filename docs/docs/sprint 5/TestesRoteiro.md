# Modelos de Teste e Registro de Resultados

## Testes de Hardware
**Membros responsáveis:** Gustavo e Lucas  

### 1. Tipos de testes escolhidos
Para avaliar o hardware desenvolvido — formado por coleiras com sensores e módulos de comunicação — foram definidos três tipos principais de testes:  

- **Teste de Usabilidade Física do Hardware**  
- **Teste de Funcionalidade dos Componentes**  
- **Teste de Robustez e Durabilidade (Resistência)**  

Esses testes foram escolhidos porque permitem avaliar aspectos centrais com base na **ISO 9241-11**: efetividade, eficiência e satisfação. São testes empíricos, baseados em observação, coleta de métricas e análise objetiva.

### 2. Detalhamento dos testes
#### 2.1 Usabilidade Física do Hardware
- **Objetivo:** verificar se os operadores conseguem instalar, manusear e ativar corretamente as coleiras.  
- **Procedimento:** cada operador instalará e ligará 3 protótipos em ambiente controlado, sem auxílio prévio.  
- **Métricas:** tempo médio de instalação; número de erros; taxa de sucesso (%).  
- **Critério de Sucesso:** instalação em menos de 10 minutos e 90% de taxa de sucesso.  
- **Justificativa:** garante ergonomia e adequação ao perfil dos operadores.  

#### 2.2 Funcionalidade dos Componentes
- **Objetivo:** validar o funcionamento dos sensores e módulos eletrônicos.  
- **Procedimento:** coleiras permanecerão ativas por 30 minutos transmitindo dados continuamente ao gateway.  
- **Métricas:** taxa de leituras corretas; pacotes recebidos; uptime.  
- **Critério de Sucesso:** pelo menos 95% de leituras válidas e ausência de falhas críticas.  
- **Justificativa:** assegura confiabilidade mínima do sistema.  

#### 2.3 Robustez e Durabilidade (Resistência)
- **Objetivo:** avaliar a resistência em condições reais de uso.  
- **Procedimento:** protótipos submetidos a vibração, variação de temperatura e longas horas de funcionamento contínuo.  
- **Métricas:** tempo até falha; falhas por ciclo; degradação de sinal.  
- **Critério de Sucesso:** operação contínua por 8 horas sem danos visíveis.  
- **Justificativa:** mede resiliência e confiabilidade em campo.  

### 3. Planejamento da execução
- **Data:** 25/09/2025  
- **Horário:** 14h às 17h  
- **Local:** Laboratório de Hardware do Inteli  
- **Testers:**  
  - 2 operadores da linha de produção (usuários técnicos)  
  - 2 integrantes da equipe de hardware (instrumentação e coleta de métricas)  

Todos os dados serão registrados em planilhas, e um relatório final consolidará análises e sugestões de melhoria.  

### 4. Ambiente de testes
- Bancadas com multímetros, osciloscópios e fontes de alimentação.  
- Protótipos de coleiras conectados a módulos de comunicação reais.  
- Simulador de vibração para reproduzir movimento dos animais.  
- Monitoramento de temperatura e umidade.  
- Gateway de recepção de dados conectado à rede interna.  

Esse ambiente permite medir tanto a performance isolada quanto o comportamento em condições próximas ao uso real.  

### 5. Contribuição para o desenvolvimento
- **Usabilidade Física:** melhora o design e a ergonomia.  
- **Funcionalidade:** garante integração correta dos componentes.  
- **Robustez:** previne falhas prematuras antes da implantação em campo.  

---

## Testes de Software
**Membro responsável:** Gabrielle  

### 1. Tipos de testes escolhidos
- **Teste Unitário**  
- **Teste de Integração**  
- **Teste de Desempenho (Stress e Carga)**  
- **Teste de Segurança**  
- **Teste de Usabilidade da Interface Web/App**  
- **Teste de Aceitação do Usuário (UAT)**  

### 2. Detalhamento dos testes
#### 2.1 Teste Unitário
- **Objetivo:** validar funções e módulos isolados.  
- **Procedimento:** testar individualmente coleta de dados, envio via MQTT e armazenamento em banco.  
- **Ferramentas:** Pytest (Python), Jest (JavaScript).  
- **Métricas:** taxa de sucesso; cobertura de código (>80%).  
- **Critério de Sucesso:** cobertura mínima de 80% e execução sem falhas críticas.  
- **Justificativa:** assegura qualidade desde a base, reduzindo bugs futuros.  

#### 2.2 Teste de Integração
- **Objetivo:** validar comunicação entre módulos.  
- **Procedimento:** simulação completa do fluxo coleira → gateway → broker MQTT → backend → dashboard.  
- **Ferramentas:** Postman/Newman, Docker Compose.  
- **Métricas:** tempo de resposta; integridade de dados.  
- **Critério de Sucesso:** latência < 200 ms; zero perda de pacotes críticos.  
- **Justificativa:** evitar falhas de integração e inconsistência nos dados.  

#### 2.3 Teste de Desempenho (Stress e Carga)
- **Objetivo:** avaliar escalabilidade e resiliência.  
- **Procedimento:** simular centenas de coleiras enviando dados simultâneos.  
- **Ferramentas:** Apache JMeter, Locust.  
- **Métricas:** requisições por segundo; tempo médio de resposta; uso de CPU/memória; taxa de falhas.  
- **Critério de Sucesso:** tempo de resposta médio < 2s; até 80% de uso de CPU/memória sem falhas.  
- **Justificativa:** garante estabilidade em cenários reais e extremos.  

#### 2.4 Teste de Segurança
- **Objetivo:** proteger dados e validar autenticação/autorização.  
- **Procedimento:** simular ataques (força bruta, SQL Injection, XSS, validação de tokens JWT).  
- **Ferramentas:** OWASP ZAP, Burp Suite.  
- **Métricas:** número de vulnerabilidades encontradas; tempo de mitigação.  
- **Critério de Sucesso:** nenhuma falha de segurança crítica; autenticação robusta.  
- **Justificativa:** fundamental para confiabilidade e proteção de dados sensíveis.  

#### 2.5 Teste de Usabilidade da Interface Web/App
- **Objetivo:** avaliar experiência de uso.  
- **Procedimento:** 3 usuários da Sauá executarão tarefas de consulta de relatórios, filtros e alertas.  
- **Métricas:** tempo de execução; erros de navegação; feedback subjetivo.  
- **Critério de Sucesso:** 90% das tarefas concluídas sem ajuda; feedback ≥ 4/5 em questionário de satisfação.  
- **Justificativa:** garante clareza e praticidade no uso diário.  

#### 2.6 Teste de Aceitação do Usuário (UAT)
- **Objetivo:** validar o sistema em ambiente real de operação.  
- **Procedimento:** rodar o sistema por 1 semana em ambiente controlado com os biólogos da Sauá.  
- **Métricas:** confiabilidade dos dados; responsividade do dashboard; taxa de incidentes reportados.  
- **Critério de Sucesso:** dados íntegros; alertas funcionando; pelo menos 80% de satisfação dos usuários.  
- **Justificativa:** último passo antes da implantação, confirmando adequação às necessidades do cliente.  

### 3. Planejamento da execução
- **Data:** 02/10/2025  
- **Horário:** 09h às 12h  
- **Local:** Laboratório do Inteli (servidores dedicados + ambiente em Docker)  
- **Testers:**  
  - 2 desenvolvedores da equipe de software (execução técnica)  
  - 1 especialista em segurança digital (pentest e auditoria)  
  - 3 usuários finais da Sauá Consultoria (testes de usabilidade e aceitação)  

Todos os testes serão documentados em relatórios individuais (por tipo de teste), e um relatório consolidado será entregue ao final, incluindo análise de riscos, plano de correção e roadmap de melhorias.

### 4. Ambiente de testes
- Servidores de homologação configurados em nuvem privada.  
- Containers Docker para backend, banco de dados e broker MQTT.  
- Banco de dados fictício e anonimizado, com volume equivalente ao esperado em operação real.  
- Monitoramento em tempo real com Grafana e Prometheus.  
- Simulação de rede com diferentes condições de latência e perda de pacotes.  
- Ambientes virtuais para compatibilidade (Windows, Linux, Android, iOS, navegadores Chrome, Firefox e Edge).  

Esse ambiente possibilita reproduzir cenários reais de uso e identificar falhas antes da implantação final.  

### 5. Contribuição para o desenvolvimento
- **Teste Unitário:** reduz retrabalho ao garantir qualidade desde o início.  
- **Teste de Integração:** confirma fluxo de dados sem falhas entre módulos.  
- **Teste de Desempenho:** assegura escalabilidade e estabilidade.  
- **Teste de Segurança:** garante proteção de dados.  
- **Teste de Usabilidade:** melhora eficiência e satisfação do usuário.  
- **Teste de Aceitação:** valida a solução completa antes da implantação real.  

---

## Registro dos Resultados

Todos os resultados dos testes foram organizados em uma **planilha de tabulação de funcionalidades**, conforme modelo abaixo:  

➡️ **Inserir aqui a planilha ou a imagem da tabela de resultados.**  

### Legenda da planilha
- 🟩 **Verde:** sucesso no teste  
- 🟥 **Vermelho:** falha crítica   

---
