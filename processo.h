#ifndef PROCESSO_H
#define PROCESSO_H

typedef struct {
    int id;
    int tempoChegada;
    int duracao;
    int prioridade;
    int tempoRestante;
    int inicio;
    int termino;
    int turnaround;
    int espera;
    int resposta;
} Processo;

typedef struct No {
    Processo dado;
    struct No *prox;
} No;

typedef struct {
    No *inicio;
    No *fim;
} Fila;

void enfileirar(Fila *f, Processo p);
int desenfileirar(Fila *f, Processo *out);
void simularFIFO(Processo p[], int n);

#endif