#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "algoritmos.h"

/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Benchmark

    Testa os algoritmos com entrada aleatoria, crescente e decrescente
    em 1000, 5000, 10000 e 50000 numeros (500000 so nos avancados).
    Cada caso roda 5 vezes e salva a media em docs/resultados.csv.

    Executar: make bench   (compila e ja roda)
*/

#define REPETICOES 5
#define MAX_BASICO 50000
#define QTD_ALGORITMOS 6
#define QTD_TAMANHOS 5

/* os 3 primeiros sao os basicos */
const char *nomes[QTD_ALGORITMOS] = {"bubble", "selection", "insertion", "merge", "quick", "heap"};
const char *entradas[3] = {"aleatoria", "crescente", "decrescente"};
int tamanhos[QTD_TAMANHOS] = {1000, 5000, 10000, 50000, 500000};

void ordenar(int alg, int v[], int n, Metricas *m) {
    switch (alg) {
        case 0: bubbleSort(v, n, m); break;
        case 1: selectionSort(v, n, m); break;
        case 2: insertionSort(v, n, m); break;
        case 3: mergeSort(v, n, m); break;
        case 4: quickSort(v, n, m); break;
        case 5: heapSort(v, n, m); break;
    }
}

/* tipo 0 = aleatoria, 1 = crescente, 2 = decrescente */
void gerar_entrada(int v[], int n, int tipo) {
    for (int i = 0; i < n; i++) {
        if (tipo == 0) {
            v[i] = rand() % 1000;
        } else if (tipo == 1) {
            v[i] = i;
        } else {
            v[i] = n - i;
        }
    }
}

int esta_ordenado(const int v[], int n) {
    for (int i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) {
            return 0;
        }
    }
    return 1;
}

int main(void) {
    srand(42);

    FILE *csv = fopen("docs/resultados.csv", "w");
    if (csv == NULL) {
        printf("Erro: nao foi possivel criar docs/resultados.csv (a pasta docs existe?)\n");
        return 1;
    }
    fprintf(csv, "algoritmo,tipo,n,tempo_ms,comparacoes,trocas\n");

    int maior = tamanhos[QTD_TAMANHOS - 1];
    int *original = malloc((size_t)maior * sizeof(int));
    int *copia = malloc((size_t)maior * sizeof(int));
    if (original == NULL || copia == NULL) {
        printf("Erro: memoria insuficiente.\n");
        free(original);
        free(copia);
        fclose(csv);
        return 1;
    }

    int combinacoes = 0;
    int erros = 0;

    printf("%-10s %-12s %8s %15s %15s %14s  %s\n", "Algoritmo", "Tipo", "n",
           "Comparacoes", "Trocas", "Media (ms)", "Ordenado?");

    for (int t = 0; t < QTD_TAMANHOS; t++) {
        int n = tamanhos[t];

        for (int e = 0; e < 3; e++) {
            /* mesma entrada para todos os algoritmos */
            gerar_entrada(original, n, e);

            for (int a = 0; a < QTD_ALGORITMOS; a++) {
                if (a < 3 && n > MAX_BASICO) {
                    continue;
                }

                Metricas m = {0, 0};
                double soma = 0.0;
                int ok = 1;

                /* repete 5 vezes e soma o tempo para tirar a media */
                for (int r = 0; r < REPETICOES; r++) {
                    for (int i = 0; i < n; i++) {
                        copia[i] = original[i];
                    }
                    m.comparacoes = 0;
                    m.trocas = 0;

                    clock_t inicio = clock();
                    ordenar(a, copia, n, &m);
                    clock_t fim = clock();
                    soma += 1000.0 * (fim - inicio) / CLOCKS_PER_SEC;

                    if (!esta_ordenado(copia, n)) {
                        ok = 0;
                    }
                }
                double media = soma / REPETICOES;
                combinacoes++;
                if (!ok) {
                    erros++;
                }

                printf("%-10s %-12s %8d %15lu %15lu %14.3f  %s\n", nomes[a], entradas[e], n,
                       m.comparacoes, m.trocas, media, ok ? "sim" : "NAO");
                fflush(stdout);

                fprintf(csv, "%s,%s,%d,%.3f,%lu,%lu\n", nomes[a], entradas[e], n,
                        media, m.comparacoes, m.trocas);
            }
        }
    }

    fclose(csv);
    free(original);
    free(copia);

    printf("\n%d combinacoes, %d ordenacoes, %d com erro\n", combinacoes,
           combinacoes * REPETICOES, erros);
    printf("Resultados salvos em docs/resultados.csv\n");

    if (erros > 0) {
        return 1;
    }
    return 0;
}
