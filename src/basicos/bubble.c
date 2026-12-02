/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Algoritmo: BUBBLE SORT
*/

#include "../algoritmos.h"

/* Compara elementos vizinhos e troca quando estao fora de ordem.
   Melhor caso O(n), pior caso O(n^2). */
void bubbleSort(int v[], int n, Metricas *m) {
    for (int i = 0; i < n - 1; i++) {
        int trocou = 0;

        /* o final do vetor ja esta ordenado */
        for (int j = 0; j < n - 1 - i; j++) {
            m->comparacoes++;
            if (v[j] > v[j + 1]) {
                int aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
                m->trocas++;
                trocou = 1;
            }
        }

        /* se nao trocou nada, pode parar */
        if (trocou == 0) {
            break;
        }
    }
}
