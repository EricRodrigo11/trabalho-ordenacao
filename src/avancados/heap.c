/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Algoritmo: HEAP SORT
*/

#include "../algoritmos.h"

/* Verifica os filhos do elemento e troca de posicao
   quando encontra um valor maior. */
static void descer(int v[], int n, int i, Metricas *m) {
    int maior = i;
    int esq = 2 * i + 1;
    int dir = 2 * i + 2;

    if (esq < n) {
        m->comparacoes++;
        if (v[esq] > v[maior]) {
            maior = esq;
        }
    }
    if (dir < n) {
        m->comparacoes++;
        if (v[dir] > v[maior]) {
            maior = dir;
        }
    }

    if (maior != i) {
        int aux = v[i];
        v[i] = v[maior];
        v[maior] = aux;
        m->trocas++;
        descer(v, n, maior, m);
    }
}

/* Monta o heap e vai levando o maior elemento para o final do vetor.
   O(n log n). Como descer e recursiva, usa O(log n) de pilha. */
void heapSort(int v[], int n, Metricas *m) {
    for (int i = n / 2 - 1; i >= 0; i--) {
        descer(v, n, i, m);
    }

    for (int i = n - 1; i > 0; i--) {
        int aux = v[0];
        v[0] = v[i];
        v[i] = aux;
        m->trocas++;
        descer(v, i, 0, m);
    }
}
