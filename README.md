# Simulador de Escalonamento de Processos — FIFO/FCFS

Trabalho teórico-prático da disciplina **Estrutura de Dados** (2º período)
**Instituto Federal do Acre — Campus Rio Branco**
Curso Superior de Tecnologia em Sistemas para Internet
Professor: Jonas Pontes

**Grupo 6** — Francisco Cainã e _[adicione aqui os demais integrantes]_

---

## Sumário

1. [Visão geral](#1-visão-geral)
2. [Organização do código](#2-organização-do-código)
3. [Como compilar e executar](#3-como-compilar-e-executar)
4. [O algoritmo FIFO/FCFS](#4-o-algoritmo-fifofcfs)
5. [Estruturas de dados e justificativa](#5-estruturas-de-dados-e-justificativa)
6. [Decisões de projeto](#6-decisões-de-projeto)
7. [Critérios de desempate](#7-critérios-de-desempate)
8. [Cálculo das métricas](#8-cálculo-das-métricas)
9. [Exemplo de execução](#9-exemplo-de-execução)
10. [Diagrama de Gantt](#10-diagrama-de-gantt)
11. [Limitações conhecidas](#11-limitações-conhecidas)

---

## 1. Visão geral

O programa simula o escalonamento de processos pelo algoritmo **FIFO/FCFS
(First In, First Out / First Come, First Served)**, um dos algoritmos clássicos
de sistemas operacionais. Ele recebe um conjunto de processos (tempo de chegada
e duração), simula a execução na CPU e apresenta:

- a **ordem de execução** dos processos;
- uma **tabela com as métricas de cada processo** (término, turnaround, espera e resposta);
- as **métricas gerais** (médias de espera, turnaround e resposta, e vazão);
- um **diagrama de Gantt** em formato texto (e, neste repositório, também em imagem).

O FIFO é **não preemptivo**: uma vez que um processo recebe a CPU, ele executa
até terminar. A prioridade não é utilizada por este algoritmo (o campo existe
na struct por compatibilidade com o enunciado e é inicializado com `0`).

## 2. Organização do código

```
.
├── main.c                  # Entrada de dados (interação com o usuário)
├── simulador.c             # Fila, ordenação e simulação FIFO + saída
├── processo.h              # Structs (Processo, No, Fila) e protótipos
├── exemplos/
│   ├── entrada1.txt        # Entrada do exemplo de execução
│   └── saida1.txt          # Saída obtida no exemplo
├── docs/
│   └── gantt_exemplo1.png  # Diagrama de Gantt do exemplo
└── README.md
```

| Arquivo | Responsabilidade |
|---|---|
| `processo.h` | Define `Processo`, `No`, `Fila` e declara as funções públicas (`enfileirar`, `desenfileirar`, `simularFIFO`). |
| `simulador.c` | Implementa a fila encadeada, a ordenação por chegada (função interna `ordenarChegada`), a simulação FIFO, o cálculo das métricas e a impressão dos resultados. |
| `main.c` | Lê a quantidade de processos, o tempo de chegada e a duração de cada um, aloca o vetor dinamicamente e chama `simularFIFO`. |

## 3. Como compilar e executar

**Requisitos:** compilador C (GCC ou Clang).

```bash
# Compilar
gcc -Wall -Wextra -std=c99 -o simulador main.c simulador.c

# Executar (modo interativo)
./simulador

# Executar com o exemplo pronto
./simulador < exemplos/entrada1.txt
```

No Windows (MinGW), use `gcc ... -o simulador.exe` e execute `simulador.exe`.

**Formato da entrada** (interativo):

```
Quantidade de processos: <n>
P1 - chegada e duracao: <chegada> <duracao>
P2 - chegada e duracao: <chegada> <duracao>
...
```

Os processos recebem `id` de 1 a `n` na ordem em que são digitados.

## 4. O algoritmo FIFO/FCFS

Regra: **o primeiro processo a chegar é o primeiro a ser atendido**, sem
interrupções.

Passo a passo da implementação (`simularFIFO`):

1. Os processos são **ordenados por tempo de chegada** (desempate pelo `id`).
2. Inicia-se o relógio da simulação em `tempo = 0` e a fila de prontos vazia.
3. A cada iteração, todos os processos com `tempoChegada <= tempo` são
   **enfileirados** (na ordem de chegada).
4. Se a fila estiver vazia (CPU ociosa), o relógio **avança** para a chegada do
   próximo processo.
5. Caso contrário, o processo da frente é **desenfileirado** e executa
   inteiramente:
   - `inicio = tempo`
   - `tempo = tempo + duracao`
   - `termino = tempo`
   - as métricas do processo são calculadas.
6. Repete-se até todos os `n` processos terminarem.
7. O programa imprime a ordem de execução, a tabela, as médias, a vazão e o Gantt.

Fluxo resumido:

```
 chegada ──► [ Fila de prontos: início → ... → fim ] ──► CPU ──► término
              (enfileirar no fim)   (desenfileirar no início)
```

## 5. Estruturas de dados e justificativa

### 5.1 `Processo` (struct)

```c
typedef struct {
    int id;             // Identificador
    int tempoChegada;   // Instante de chegada (arrival time)
    int duracao;        // Tempo total de CPU (burst time)
    int prioridade;     // Não usada no FIFO (inicializada com 0)
    int tempoRestante;  // Inicializado com duracao; zerado ao terminar
    int inicio;         // Primeiro instante em que usou a CPU
    int termino;        // Completion time
    int turnaround;     // Turnaround time
    int espera;         // Waiting time
    int resposta;       // Response time
} Processo;
```

Contém os atributos exigidos no enunciado e mais cinco campos para armazenar os
resultados da simulação por processo.

### 5.2 Fila encadeada (`Fila` + `No`)

```c
typedef struct No {
    Processo dado;
    struct No *prox;
} No;

typedef struct {
    No *inicio;
    No *fim;
} Fila;
```

**Por que uma fila?** O FIFO é, por definição, uma disciplina de fila: o
primeiro elemento que entra é o primeiro que sai. A fila representa a **fila de
processos prontos** do sistema operacional, e o comportamento do algoritmo
corresponde diretamente às duas operações da estrutura:

- `enfileirar` → processo chega e entra no **fim** da fila;
- `desenfileirar` → CPU fica livre e atende o processo do **início** da fila.

**Por que encadeada (e não um vetor)?**

- `enfileirar` e `desenfileirar` têm custo **O(1)**, pois a fila mantém
  ponteiros para o início **e** para o fim; não há deslocamento de elementos.
- Não exige conhecer o tamanho máximo da fila antecipadamente: os nós são
  alocados dinamicamente (`malloc`) apenas quando o processo chega e liberados
  (`free`) quando ele sai.
- Evita o problema de desperdício de espaço de uma fila em vetor linear (que
  exigiria fila circular).

### 5.3 Vetor dinâmico de processos

Os processos lidos são armazenados em um vetor alocado com `malloc` em `main.c`
(tamanho `n` informado pelo usuário). Ele é usado para:

- guardar a entrada;
- ser **ordenado por chegada** antes da simulação;
- armazenar, na ordem de execução, os processos já com as métricas calculadas
  (a posição `p[feitos]` é sobrescrita com o resultado; isso é seguro porque
  `feitos <= idx` sempre, ou seja, o processo daquela posição já foi copiado
  para a fila).

### 5.4 Ordenação por chegada

Utiliza **Bubble Sort** (`ordenarChegada`), com complexidade O(n²). Foi escolhido
pela simplicidade e por ser **estável**, o que preserva a ordem de entrada em
caso de empate. Para os tamanhos de entrada deste simulador (digitados
manualmente), o custo é irrelevante.

### 5.5 Complexidade

| Etapa | Complexidade |
|---|---|
| Ordenação por chegada | O(n²) |
| Simulação (cada processo enfileirado e desenfileirado uma vez) | O(n) |
| Operações da fila (`enfileirar` / `desenfileirar`) | O(1) cada |

## 6. Decisões de projeto

- **Modularização:** interface (`processo.h`), lógica (`simulador.c`) e entrada
  (`main.c`) separadas; a função `ordenarChegada` é `static`, ficando
  encapsulada no módulo do simulador.
- **Entrada fora de ordem:** o usuário pode digitar os processos em qualquer
  ordem; o simulador os ordena por chegada antes de simular.
- **CPU ociosa:** se a fila esvazia e o próximo processo ainda não chegou, o
  relógio salta para o instante da próxima chegada. Esse intervalo aparece como
  lacuna no Gantt.
- **Cópia por valor na fila:** o `Processo` é copiado para dentro do nó, o que
  mantém a fila independente do vetor original.
- **Tratamento de erro de memória:** se `malloc` falhar ao enfileirar, o
  programa encerra com `EXIT_FAILURE`; não há vazamento, pois todo nó
  desenfileirado é liberado com `free`.
- **Prioridade:** campo mantido na struct (conforme o enunciado), mas ignorado
  pelo FIFO.

## 7. Critérios de desempate

Quando dois ou mais processos têm o **mesmo tempo de chegada**, o desempate é
feito pelo **menor `id`**, ou seja, pela ordem em que foram digitados.
Isso é aplicado na ordenação inicial (`ordenarChegada`) e mantém a regra
"primeiro a chegar, primeiro a ser servido".

Se um processo chega exatamente no instante em que outro termina
(`tempoChegada == tempo`), ele já é considerado na fila nesse instante
(condição `<=`).

## 8. Cálculo das métricas

Para cada processo:

| Métrica | Fórmula | No código |
|---|---|---|
| Completion Time (término) | instante em que termina | `termino = tempo` (após somar a duração) |
| Turnaround Time | Completion − Arrival | `turnaround = termino - tempoChegada` |
| Waiting Time | Turnaround − Burst | `espera = turnaround - duracao` |
| Response Time | Primeira execução − Arrival | `resposta = inicio - tempoChegada` |

> No FIFO (não preemptivo) o processo executa de uma vez só, portanto
> **tempo de espera = tempo de resposta**.

Para o algoritmo como um todo:

| Métrica | Fórmula |
|---|---|
| Tempo médio de espera | soma das esperas / n |
| Tempo médio de retorno | soma dos turnarounds / n |
| Tempo médio de resposta | soma das respostas / n |
| Vazão (Throughput) | n / (término do último − chegada do primeiro) |

A vazão é expressa em **processos por unidade de tempo**. O intervalo total
inclui eventuais períodos de CPU ociosa entre o primeiro instante de chegada e o
término do último processo.

## 9. Exemplo de execução

### Processos utilizados

| Processo | Chegada | Duração |
|---|---|---|
| P1 | 0 | 5 |
| P2 | 1 | 3 |
| P3 | 2 | 8 |
| P4 | 3 | 2 |
| P5 | 20 | 4 |

(P5 chega depois que a CPU já ficou ociosa, para demonstrar esse caso.)

### Entrada (`exemplos/entrada1.txt`)

```
5
0 5
1 3
2 8
3 2
20 4
```

### Saída obtida

```
Ordem de execucao: P1 P2 P3 P4 P5

PID | Cheg | Dur | Ini | Term | Turn | Esp | Resp
P1  | 0    | 5   | 0   | 5    | 5    | 0   | 0
P2  | 1    | 3   | 5   | 8    | 7    | 4   | 4
P3  | 2    | 8   | 8   | 16   | 14   | 6   | 6
P4  | 3    | 2   | 16  | 18   | 15   | 13  | 13
P5  | 20   | 4   | 20  | 24   | 4    | 0   | 0

Media Espera: 4.60 | Media Turnaround: 9.00 | Media Resposta: 4.60 | Vazao: 0.2083
Gantt: | P1 (0-5) | P2 (5-8) | P3 (8-16) | P4 (16-18) | P5 (20-24) |
```

### Conferência manual dos resultados

- Espera média: (0 + 4 + 6 + 13 + 0) / 5 = **4,60**
- Turnaround médio: (5 + 7 + 14 + 15 + 4) / 5 = **9,00**
- Resposta média: igual à espera no FIFO = **4,60**
- Vazão: 5 processos / (24 − 0) = **0,2083 processos/unidade de tempo**

Exemplo de cálculo para **P4**: chegou em 3, iniciou em 16 e terminou em 18.
Turnaround = 18 − 3 = 15; espera = 15 − 2 = 13; resposta = 16 − 3 = 13.

## 10. Diagrama de Gantt

![Diagrama de Gantt - FIFO](docs/gantt_exemplo1.png)

Cada linha representa um processo. A barra **colorida** indica o intervalo em que
o processo está executando na CPU; a barra **hachurada em cinza** indica o tempo
em que ele ficou **esperando na fila** (da chegada até o início da execução, ou
seja, o *Waiting Time*). Como o FIFO é não preemptivo, cada processo tem uma
única barra de execução. Entre 18 e 20 a CPU fica ociosa.

Versão em texto:

```
Tempo:  0        5      8              16   18  20      24
        |   P1   |  P2  |      P3      | P4 |///|  P5   |
                                              ^
                                    CPU ociosa (18–20)
```

| Processo | Intervalo de execução |
|---|---|
| P1 | 0 – 5 |
| P2 | 5 – 8 |
| P3 | 8 – 16 |
| P4 | 16 – 18 |
| — | 18 – 20 (CPU ociosa) |
| P5 | 20 – 24 |

## 11. Limitações conhecidas

- O retorno do `scanf` para os dados de cada processo não é validado; entradas
  não numéricas podem produzir resultados incorretos.
- Valores negativos de chegada ou duração não são rejeitados.
- O Gantt impresso pelo programa não mostra os intervalos ociosos de forma
  explícita (eles aparecem apenas como "salto" entre os tempos).
- A ordenação O(n²) é adequada para poucos processos; para grandes volumes
  seria recomendável usar um algoritmo O(n log n) (por exemplo, `qsort`).
