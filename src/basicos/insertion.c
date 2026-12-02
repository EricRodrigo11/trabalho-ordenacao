/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Algoritmo: INSERTION SORT
*/

#include "../algoritmos.h"

/* Pega cada elemento e coloca na posicao certa da parte ja ordenada.
   Melhor caso O(n), pior caso O(n^2).
   Aqui as trocas contam cada vez que um elemento anda para a direita. */
void insertionSort(int v[], int n, Metricas *m) {
    for (int i = 1; i < n; i++) {
        int chave = v[i];
        int j = i - 1;

        /* move para a direita os maiores que a chave */
        while (j >= 0) {
            m->comparacoes++;
            if (v[j] > chave) {
                v[j + 1] = v[j];
                m->trocas++;
                j--;
            } else {
                break;
            }
        }

        v[j + 1] = chave;
    }
}
