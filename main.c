#include <stdio.h>
#include <stdlib.h>
#include "processo.h"

int main(void) {
    int n;
    printf("Quantidade de processos: ");
    if (scanf("%d", &n) != 1 || n <= 0) return 1;

    Processo *p = malloc((size_t)n * sizeof(Processo));
    if (!p) return 1;

    for (int i = 0; i < n; i++) {
        p[i].id = i + 1;
        p[i].prioridade = 0;
        printf("P%d - chegada e duracao: ", p[i].id);
        scanf("%d %d", &p[i].tempoChegada, &p[i].duracao);
        p[i].tempoRestante = p[i].duracao;
    }

    simularFIFO(p, n);
    free(p);
    return 0;
}