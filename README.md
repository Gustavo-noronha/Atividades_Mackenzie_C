# Atividades de Programação em C — Mackenzie

Repositório dedicado aos laboratórios, exercícios práticos e projetos desenvolvidos em **C** durante a graduação em Ciência da Computação na Universidade Presbiteriana Mackenzie.

## Estrutura do Repositório

### Laboratórios
- **Lab1** — Exercícios introdutórios em C.
- **Lab2** — Estruturas de controle e lógica.
- **Lab3** — Exercícios práticos.
- **Lab5** — Exercícios práticos.
- **Lab7** — Exercícios práticos.

### Projetos
- **Sistema de Análise de Consumo de Energia** — Programa em C para leitura e análise de dados de consumo energético.
- **Trabalho_Safe_Drive** — Motor de decisão em C para um sistema **ADAS (Advanced Driver Assistance Systems)** focado no processamento de telemetria veicular.
  - **Arquitetura:** Desenvolvido exclusivamente com matrizes bidimensionais (sem uso de `structs`, alocação dinâmica, ponteiros explícitos ou variáveis globais), com separação estrita entre entrada, processamento e saída.
  - **Funcionalidades:**
    - Menu interativo com suporte a até 100 amostras (incluindo geração de 50 registros aleatórios iniciais e inserção manual).
    - **Fusão de sensores:** Extração da mediana entre leituras de radar, lidar e câmera para filtragem de ruídos.
    - **Distância segura de frenagem:** Cálculo dinâmico baseado na velocidade, atrito da via e sensibilidade do ADAS (*Esportivo*, *Normal* ou *Seguro*).
    - **Análise de risco frontal (AEB)** e **Assistente de faixa dinâmico** (com ajuste progressivo da margem lateral acima de 80 km/h).
    - **Relatório de telemetria:** Painel consolidado com tradução de alertas e decisão geral do sistema (*Normal*, *Atenção* ou *Intervenção Crítica Exigida*).

## Tecnologias Utilizadas
- **Linguagem:** C
- **Compilação:** GCC / Dev-C++ / VS Code

## Como executar
1. Clone o repositório:
   ```bash
   git clone https://github.com/Gustavo-noronha/Atividades_Mackenzie_C.git

2.   Entre na pasta desejada e compile o arquivo .c
   ```bash
gcc main.c -o programa
./programa
