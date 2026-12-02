#include <stdio.h>
#include <stdlib.h>
#include "../src/algoritmos.h"

/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Testes automatizados

    Cada algoritmo ordena varios vetores e o resultado e comparado,
    posicao por posicao, com o qsort da biblioteca padrao.

    Executar: make test
*/

#define MAX 10000
#define QTD_ALGORITMOS 6

const char *nomes[QTD_ALGORITMOS] = {"bubble", "selection", "insertion", "merge", "quick", "heap"};

int entrada[MAX];
int v[MAX];
int esperado[MAX];

int testes = 0;
int falhas = 0;

void ordenar(int alg, int vet[], int n, Metricas *m) {
    switch (alg) {
        case 0: bubbleSort(vet, n, m); break;
        case 1: selectionSort(vet, n, m); break;
        case 2: insertionSort(vet, n, m); break;
        case 3: mergeSort(vet, n, m); break;
        case 4: quickSort(vet, n, m); break;
        case 5: heapSort(vet, n, m); break;
    }
}

void conferir(int ok, const char *algoritmo, const char *caso) {
    testes++;
    if (ok) {
        printf("PASSOU: %s - %s\n", algoritmo, caso);
    } else {
        falhas++;
        printf("FALHOU: %s - %s\n", algoritmo, caso);
    }
}

/* usado pelo qsort */
int comparar(const void *a, const void *b) {
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y) {
        return -1;
    }
    if (x > y) {
        return 1;
    }
    return 0;
}

/* tipo 0 = aleatorio com negativos, 1 = crescente, 2 = decrescente,
   3 = muitos repetidos, 4 = todos iguais */
void gerar(int n, int tipo) {
    for (int i = 0; i < n; i++) {
        if (tipo == 0) {
            entrada[i] = rand() % 2001 - 1000;
        } else if (tipo == 1) {
            entrada[i] = i;
        } else if (tipo == 2) {
            entrada[i] = n - i;
        } else if (tipo == 3) {
            entrada[i] = rand() % 5;
        } else {
            entrada[i] = 7;
        }
    }
}

/* ordena a entrada com o algoritmo e compara com o resultado do qsort */
void testar(int alg, int n, const char *caso) {
    Metricas m = {0, 0};
    int iguais = 1;

    for (int i = 0; i < n; i++) {
        v[i] = entrada[i];
        esperado[i] = entrada[i];
    }
    qsort(esperado, (size_t)n, sizeof(int), comparar);
    ordenar(alg, v, n, &m);

    for (int i = 0; i < n; i++) {
        if (v[i] != esperado[i]) {
            iguais = 0;
        }
    }
    conferir(iguais, nomes[alg], caso);
}

void testar_algoritmo(int alg) {
    srand(42);   /* mesmos vetores para todos os algoritmos */

    testar(alg, 0, "vetor vazio");

    entrada[0] = 7;
    testar(alg, 1, "um elemento");

    entrada[0] = 1;
    entrada[1] = 2;
    testar(alg, 2, "dois elementos em ordem");

    entrada[0] = 2;
    entrada[1] = 1;
    testar(alg, 2, "dois elementos invertidos");

    gerar(200, 4);
    testar(alg, 200, "todos iguais");

    gerar(200, 1);
    testar(alg, 200, "ja ordenado");

    gerar(200, 2);
    testar(alg, 200, "ordem decrescente");

    gerar(200, 0);
    testar(alg, 200, "aleatorio com negativos");

    gerar(200, 3);
    testar(alg, 200, "muitos repetidos");

    gerar(MAX, 0);
    testar(alg, MAX, "10000 elementos aleatorios");

    gerar(MAX, 2);
    testar(alg, MAX, "10000 elementos em ordem decrescente");
}

/* ordena n numeros do tipo pedido e devolve as metricas */
Metricas medir(int alg, int tipo, int n) {
    Metricas m = {0, 0};

    gerar(n, tipo);
    for (int i = 0; i < n; i++) {
        v[i] = entrada[i];
    }
    ordenar(alg, v, n, &m);
    return m;
}

/* valores esperados para n = 10: n-1 = 9 e n(n-1)/2 = 45 */
void testar_metricas(void) {
    Metricas m;

    m = medir(0, 1, 10);
    conferir(m.comparacoes == 9 && m.trocas == 0, "bubble", "metricas no melhor caso");

    m = medir(0, 2, 10);
    conferir(m.comparacoes == 45 && m.trocas == 45, "bubble", "metricas no pior caso");

    m = medir(1, 1, 10);
    conferir(m.comparacoes == 45 && m.trocas == 0, "selection", "metricas com vetor ordenado");

    m = medir(2, 1, 10);
    conferir(m.comparacoes == 9 && m.trocas == 0, "insertion", "metricas no melhor caso");

    m = medir(2, 2, 10);
    conferir(m.trocas == 45, "insertion", "metricas no pior caso");

    for (int alg = 0; alg < QTD_ALGORITMOS; alg++) {
        m = medir(alg, 1, 1);
        conferir(m.comparacoes == 0 && m.trocas == 0, nomes[alg], "um elemento sem comparacoes");
    }
}

int main(void) {
    for (int alg = 0; alg < QTD_ALGORITMOS; alg++) {
        testar_algoritmo(alg);
    }
    testar_metricas();

    printf("\n%d de %d testes passaram\n", testes - falhas, testes);
    if (falhas > 0) {
        return 1;
    }
    return 0;
}
