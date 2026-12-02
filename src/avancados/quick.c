/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Algoritmo: QUICK SORT
*/

#include "../algoritmos.h"

/* Usa o elemento do meio como pivo, passa os menores para a esquerda
   e os maiores para a direita, e depois ordena cada lado.
   Caso medio O(n log n), pior caso O(n^2) quando o pivo e ruim. */
static void quick_recursivo(int v[], int esq, int dir, Metricas *m) {
    int i = esq;
    int j = dir;
    int pivo = v[(esq + dir) / 2];

    while (i <= j) {
        /* procura pela esquerda um elemento que nao seja menor que o pivo */
        m->comparacoes++;
        while (v[i] < pivo) {
            i++;
            m->comparacoes++;
        }

        /* procura pela direita um elemento que nao seja maior que o pivo */
        m->comparacoes++;
        while (v[j] > pivo) {
            j--;
            m->comparacoes++;
        }

        if (i <= j) {
            if (i < j) {
                int aux = v[i];
                v[i] = v[j];
                v[j] = aux;
                m->trocas++;
            }
            i++;
            j--;
        }
    }

    if (esq < j) {
        quick_recursivo(v, esq, j, m);
    }
    if (i < dir) {
        quick_recursivo(v, i, dir, m);
    }
}

void quickSort(int v[], int n, Metricas *m) {
    if (n < 2) {
        return;
    }
    quick_recursivo(v, 0, n - 1, m);
}
