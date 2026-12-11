#include <stdio.h>
#include <stdlib.h>
#include "processo.h"

void enfileirar(Fila *f, Processo p) {
    No *novo = malloc(sizeof(No));
    if (!novo) exit(EXIT_FAILURE);
    novo->dado = p;
    novo->prox = NULL;
    if (!f->inicio) f->inicio = novo;
    else f->fim->prox = novo;
    f->fim = novo;
}

int desenfileirar(Fila *f, Processo *out) {
    if (!f->inicio) return 0;
    No *temp = f->inicio;
    *out = temp->dado;
    f->inicio = temp->prox;
    if (!f->inicio) f->fim = NULL;
    free(temp);
    return 1;
}

static void ordenarChegada(Processo p[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            if (p[j].tempoChegada > p[j + 1].tempoChegada ||
               (p[j].tempoChegada == p[j + 1].tempoChegada && p[j].id > p[j + 1].id)) {
                Processo tmp = p[j];
                p[j] = p[j + 1];
                p[j + 1] = tmp;
            }
        }
    }
}

void simularFIFO(Processo p[], int n) {
    ordenarChegada(p, n);
    Fila fila = {NULL, NULL};

    int tempo = 0, idx = 0, feitos = 0;
    double somaEspera = 0, somaTurn = 0, somaResp = 0;

    printf("\nOrdem de execucao: ");
    while (feitos < n) {
        while (idx < n && p[idx].tempoChegada <= tempo) {
            enfileirar(&fila, p[idx++]);
        }
        if (!fila.inicio) {
            tempo = p[idx].tempoChegada;
            continue;
        }

        Processo atual;
        desenfileirar(&fila, &atual);

        atual.inicio = tempo;
        atual.resposta = atual.inicio - atual.tempoChegada;
        tempo += atual.duracao;
        atual.termino = tempo;
        atual.turnaround = atual.termino - atual.tempoChegada;
        atual.espera = atual.turnaround - atual.duracao;
        atual.tempoRestante = 0;

        p[feitos++] = atual;
        somaEspera += atual.espera;
        somaTurn += atual.turnaround;
        somaResp += atual.resposta;

        printf("P%d ", atual.id);
    }

    printf("\n\nPID | Cheg | Dur | Ini | Term | Turn | Esp | Resp\n");
    for (int i = 0; i < n; i++) {
        printf("P%-2d | %-4d | %-3d | %-3d | %-4d | %-4d | %-3d | %-4d\n",
               p[i].id, p[i].tempoChegada, p[i].duracao, p[i].inicio,
               p[i].termino, p[i].turnaround, p[i].espera, p[i].resposta);
    }

    int tempoTotal = p[n - 1].termino - p[0].tempoChegada;
    double vazao = tempoTotal > 0 ? (double)n / tempoTotal : 0.0;

    printf("\nMedia Espera: %.2f | Media Turnaround: %.2f | Media Resposta: %.2f | Vazao: %.4f\n",
           somaEspera / n, somaTurn / n, somaResp / n, vazao);

    printf("Gantt: ");
    for (int i = 0; i < n; i++) printf("| P%d (%d-%d) ", p[i].id, p[i].inicio, p[i].termino);
    printf("|\n");
}