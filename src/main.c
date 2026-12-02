#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algoritmos.h"

/*
    Aluno(a): [COLOQUE SEU NOME]
    Disciplina: [NOME DA DISCIPLINA]
    Professor(a): [NOME DO PROFESSOR]
    Programa principal

    Compilar: make
    Executar:
        ./sort_main 1000 bubble   roda so o Bubble Sort com 1000 numeros
        ./sort_main 1000          roda todos os algoritmos
        ./sort_main               abre o menu
*/

#define MAX_N 500000
#define MAX_BASICO 50000   /* limite para os algoritmos O(n^2) */
#define MOSTRAR 20
#define QTD_ALGORITMOS 6

/* os 3 primeiros sao os basicos */
const char *nomes[QTD_ALGORITMOS] = {"bubble", "selection", "insertion", "merge", "quick", "heap"};

/* chama o algoritmo escolhido */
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

int esta_ordenado(const int v[], int n) {
    for (int i = 1; i < n; i++) {
        if (v[i - 1] > v[i]) {
            return 0;
        }
    }
    return 1;
}

/* mostra no maximo 20 numeros */
void imprimir(const int v[], int n) {
    int limite = n;
    if (limite > MOSTRAR) {
        limite = MOSTRAR;
    }

    for (int i = 0; i < limite; i++) {
        printf("%d ", v[i]);
    }
    if (n > MOSTRAR) {
        printf("... (%d numeros no total)", n);
    }
    printf("\n");
}

void cabecalho(void) {
    printf("\n%-10s %15s %15s %12s  %s\n",
           "Algoritmo", "Comparacoes", "Trocas", "Tempo (ms)", "Ordenado?");
}

/* ordena uma copia para todos usarem o mesmo vetor */
void executar(int alg, const int original[], int copia[], int n) {
    Metricas m = {0, 0};

    if (alg < 3 && n > MAX_BASICO) {
        printf("%-10s pulado (algoritmos basicos vao ate %d numeros)\n", nomes[alg], MAX_BASICO);
        return;
    }

    for (int i = 0; i < n; i++) {
        copia[i] = original[i];
    }

    clock_t inicio = clock();
    ordenar(alg, copia, n, &m);
    clock_t fim = clock();
    double tempo = 1000.0 * (fim - inicio) / CLOCKS_PER_SEC;   /* em ms */

    printf("%-10s %15lu %15lu %12.3f  ", nomes[alg], m.comparacoes, m.trocas, tempo);
    if (esta_ordenado(copia, n)) {
        printf("sim\n");
    } else {
        printf("NAO\n");
    }
}

/* procura o algoritmo pelo nome, -1 se nao achar */
int buscar_algoritmo(const char *nome) {
    for (int i = 0; i < QTD_ALGORITMOS; i++) {
        if (strcmp(nome, nomes[i]) == 0) {
            return i;
        }
    }
    return -1;
}

void uso(void) {
    printf("Uso: ./sort_main <quantidade> [algoritmo]\n");
    printf("Algoritmos: bubble, selection, insertion, merge, quick, heap\n");
}

/* ./sort_main N [algoritmo] */
int modo_terminal(int argc, char *argv[]) {
    char *resto;
    long valor = strtol(argv[1], &resto, 10);
    int escolhido = -1;   /* -1 = roda todos */

    /* nao aceita entradas como 10abc */
    if (resto == argv[1] || *resto != '\0' || valor < 1 || valor > MAX_N) {
        printf("Quantidade invalida, use um valor entre 1 e %d.\n", MAX_N);
        return 1;
    }
    int n = (int)valor;
    if (argc == 3) {
        escolhido = buscar_algoritmo(argv[2]);
        if (escolhido == -1) {
            printf("Algoritmo desconhecido: %s\n", argv[2]);
            uso();
            return 1;
        }
    }

    int *original = malloc((size_t)n * sizeof(int));
    int *copia = malloc((size_t)n * sizeof(int));
    if (original == NULL || copia == NULL) {
        printf("Erro: memoria insuficiente.\n");
        free(original);
        free(copia);
        return 1;
    }

    for (int i = 0; i < n; i++) {
        original[i] = rand() % 1000;   /* numeros de 0 a 999 */
    }

    printf("Entrada: %d numeros aleatorios (semente 42)\n", n);
    cabecalho();
    for (int i = 0; i < QTD_ALGORITMOS; i++) {
        if (escolhido == -1 || escolhido == i) {
            executar(i, original, copia, n);
        }
    }

    free(original);
    free(copia);
    return 0;
}

/* limpa o resto da linha digitada */
void limpar_buffer(void) {
    int c;
    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

/* le um numero e pede de novo se for invalido */
int ler_inteiro(void) {
    int valor;

    while (scanf("%d", &valor) != 1) {
        if (feof(stdin)) {
            exit(0);
        }
        limpar_buffer();
        printf("Valor invalido, digite um numero inteiro: ");
    }
    limpar_buffer();
    return valor;
}

int ler_quantidade(void) {
    int n;

    printf("Quantos numeros? ");
    n = ler_inteiro();
    while (n < 1 || n > MAX_BASICO) {
        printf("Digite um valor entre 1 e %d: ", MAX_BASICO);
        n = ler_inteiro();
    }
    return n;
}

void mostrar_resultados(const int original[], int copia[], int n) {
    printf("\nAntes:  ");
    imprimir(original, n);

    cabecalho();
    for (int i = 0; i < QTD_ALGORITMOS; i++) {
        executar(i, original, copia, n);
    }

    printf("\nDepois: ");
    imprimir(copia, n);
}

void menu(void) {
    int opcao;

    printf("==============================\n");
    printf("   ALGORITMOS DE ORDENACAO\n");
    printf("==============================\n");

    do {
        printf("\n1 - Digitar os numeros\n");
        printf("2 - Gerar numeros aleatorios\n");
        printf("3 - Ver exemplo pronto\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");
        opcao = ler_inteiro();

        if (opcao == 1 || opcao == 2) {
            int n = ler_quantidade();
            int *original = malloc((size_t)n * sizeof(int));
            int *copia = malloc((size_t)n * sizeof(int));
            if (original == NULL || copia == NULL) {
                printf("Erro: memoria insuficiente.\n");
                free(original);
                free(copia);
                continue;
            }

            if (opcao == 1) {
                for (int i = 0; i < n; i++) {
                    printf("Numero %d: ", i + 1);
                    original[i] = ler_inteiro();
                }
            } else {
                for (int i = 0; i < n; i++) {
                    original[i] = rand() % 1000;
                }
            }

            mostrar_resultados(original, copia, n);
            free(original);
            free(copia);
        } else if (opcao == 3) {
            int exemplo[] = {64, 34, 25, 12, 22, 11, 90};
            int copia[7];
            mostrar_resultados(exemplo, copia, 7);
        } else if (opcao != 0) {
            printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    printf("Fim do programa.\n");
}

int main(int argc, char *argv[]) {
    srand(42);   /* semente fixa para repetir os mesmos numeros */

    if (argc == 1) {
        menu();
        return 0;
    }
    if (argc > 3) {
        uso();
        return 1;
    }
    return modo_terminal(argc, argv);
}
