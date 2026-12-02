/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Algoritmo: MERGE SORT
*/

#include <stdio.h>
#include <stdlib.h>
#include "../algoritmos.h"

/* Junta as duas metades ja ordenadas usando o vetor auxiliar.
   As trocas contam as copias de volta para o vetor. */
static void intercalar(int v[], int aux[], int ini, int meio, int fim, Metricas *m) {
    int i = ini;
    int j = meio + 1;
    int k = ini;

    while (i <= meio && j <= fim) {
        m->comparacoes++;
        if (v[i] <= v[j]) {   /* "<=" mantem a ordem dos iguais */
            aux[k++] = v[i++];
        } else {
            aux[k++] = v[j++];
        }
    }

    /* copia o que sobrou */
    while (i <= meio) {
        aux[k++] = v[i++];
    }
    while (j <= fim) {
        aux[k++] = v[j++];
    }

    for (k = ini; k <= fim; k++) {
        v[k] = aux[k];
        m->trocas++;
    }
}

/* Divide o vetor ao meio, ordena cada parte e junta. */
static void merge_recursivo(int v[], int aux[], int ini, int fim, Metricas *m) {
    if (ini >= fim) {
        return;
    }

    int meio = (ini + fim) / 2;
    merge_recursivo(v, aux, ini, meio, m);
    merge_recursivo(v, aux, meio + 1, fim, m);
    intercalar(v, aux, ini, meio, fim, m);
}

/* O(n log n) em todos os casos. Usa um vetor auxiliar do mesmo tamanho. */
void mergeSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }

    int *aux = malloc((size_t)n * sizeof(int));
    if (aux == NULL) {
        fprintf(stderr, "mergeSort: memoria insuficiente, vetor nao foi ordenado\n");
        return;
    }

    merge_recursivo(v, aux, 0, n - 1, m);
    free(aux);
}
