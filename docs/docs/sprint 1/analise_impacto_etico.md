---
title: Análise de Impacto Ético
sidebar_position: 2
slug: /analise-impacto-etico
---

# Impactos Sociais e Ambientais da Solução

Esta seção contempla a análise de impacto ético da solução de GPS-telemetria embarcada proposta pelo projeto Mapinguari, abordando aspectos como privacidade, equidade, transparência, responsabilidade social e viés. A análise é baseada nos princípios éticos fundamentais e busca garantir que a tecnologia desenvolvida contribua positivamente para a conservação da biodiversidade e o bem-estar das comunidades locais.

1.  **Privacidade e Proteção de Dados**
    A tecnologia proposta (coleiras de GPS-telemetria com processamento local em edge computing), coleta informações de localização e dados de sensores embarcados (atividade, temperatura, aceleração) de animais silvestres.

        - Natureza dos dados: não há coleta de dados pessoais de indivíduos humanos, mas os dados de fauna, especialmente de espécies ameaçadas, são classificados como dados sensíveis ambientais.

        - Coleta e armazenamento: os dados são processados localmente na coleira e apenas informações filtradas e relevantes são transmitidas para a central, reduzindo exposição de dados brutos.

        - Proteção e conformidade: os dados são armazenados de forma criptografada, com controle de acesso restrito, seguindo princípios similares aos exigidos pela LGPD (Lei Geral de Proteção de Dados) e GDPR no que diz respeito a dados sensíveis.

        - Justificativa: a não coleta de dados pessoais humanos evita riscos diretos à privacidade individual, porém exige cuidados para impedir que dados de localização sejam usados indevidamente (ex.: caça ilegal).

2.  **Equidade e Justiça**
    A solução é projetada para democratizar o acesso à telemetria de fauna, atualmente restrita a poucos projetos com alto financiamento devido ao custo elevado dos equipamentos importados.

        - Impactos positivos: permite que instituições menores (ONGs, universidades regionais, comunidades tradicionais) realizem monitoramento de fauna sem depender de grandes fundos ou importações.

        - Riscos de disparidade: existe a possibilidade de que o acesso inicial seja concentrado em parceiros institucionais maiores, caso não haja política clara de distribuição.

        - Medidas de mitigação: estabelecimento de programas de capacitação e subsídios para comunidades e órgãos ambientais locais, garantindo que regiões com menos recursos tenham condições de adotar a tecnologia.

3.  **Transparência e Consentimento Informado**
    O projeto prevê parcerias com órgãos ambientais, institutos de pesquisa e comunidades locais.

        - Transparência: antes da instalação das coleiras, os objetivos, métodos e potenciais impactos são comunicados de forma clara às equipes envolvidas e aos órgãos responsáveis.

        - Consentimento: em pesquisas de campo, o consentimento é formalizado por meio de autorizações oficiais (ex.: licenças do ICMBio e órgãos estaduais).

        - Acesso à informação: relatórios técnicos e resumos de resultados podem ser compartilhados com a comunidade científica e parceiros, respeitando restrições de dados sensíveis.

4.  **Responsabilidade Social**
    A tecnologia contribui para diversos Objetivos de Desenvolvimento Sustentável (ODS), incluindo:

        - ODS 15 – Vida Terrestre: conservação de ecossistemas e proteção da biodiversidade.

        - ODS 13 – Ação Contra a Mudança Global do Clima: monitoramento de fauna como indicador de saúde ambiental.

        - ODS 9 – Indústria, Inovação e Infraestrutura: desenvolvimento de tecnologia nacional adaptada a biomas brasileiros.
            Impactos positivos:
                - Redução de custos e barreiras tecnológicas para conservação.
                - Diminuição da necessidade de deslocamento frequente de equipes, reduzindo emissões.
            Impactos potenciais negativos:
                - Interferência mínima no comportamento animal devido ao uso de coleiras.
                - Risco de mau uso de dados por terceiros.

            Medidas de mitigação: protocolos éticos de captura e monitoramento, segurança cibernética, auditorias periódicas.

5.  **Viés e Discriminação**
    A tecnologia utiliza algoritmos para filtrar dados relevantes (ex.: detecção de padrões de deslocamento).

        - Risco de viés: se o treinamento dos algoritmos for baseado em dados limitados a certas espécies ou regiões, o sistema pode ter menor precisão para outros contextos.

        - Risco de exclusão: projetos em biomas fora do Pantanal podem ter menor prioridade no início, o que pode retardar benefícios para outras regiões.


        - Medidas de mitigação:
            - Ampliação gradual da base de dados para incluir múltiplos biomas e espécies.
            - Auditoria técnica dos algoritmos para identificar padrões de erro ou enviesamento.
            - Parcerias com instituições diversas para coleta de dados representativos.
