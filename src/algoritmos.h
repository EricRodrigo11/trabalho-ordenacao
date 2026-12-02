#ifndef ALGORITMOS_H
#define ALGORITMOS_H

#include "metricas.h"

/* basicos: O(n^2) */
void bubbleSort(int v[], int n, Metricas *m);
void selectionSort(int v[], int n, Metricas *m);
void insertionSort(int v[], int n, Metricas *m);

/* avancados: O(n log n) no caso medio (o Quick pode chegar a O(n^2)) */
void mergeSort(int v[], int n, Metricas *m);
void quickSort(int v[], int n, Metricas *m);
void heapSort(int v[], int n, Metricas *m);

#endif
