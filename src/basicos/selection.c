/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Algoritmo: SELECTION SORT
*/

#include "../algoritmos.h"

/* Procura o menor elemento e coloca na posicao certa.
   O(n^2) em todos os casos, mas faz poucas trocas. */
void selectionSort(int v[], int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int pos_menor = i;

        /* procura o menor no resto do vetor */
        for (int j = i + 1; j < n; j++) {
            m->comparacoes++;
            if (v[j] < v[pos_menor]) {
                pos_menor = j;
            }
        }

        /* troca so se precisar */
        if (pos_menor != i) {
            int aux = v[i];
            v[i] = v[pos_menor];
            v[pos_menor] = aux;
            m->trocas++;
        }
    }
}
