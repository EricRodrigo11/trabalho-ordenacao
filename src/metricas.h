#ifndef METRICAS_H   /* evita incluir o arquivo duas vezes */
#define METRICAS_H

/* Contadores usados nos algoritmos (nunca ficam negativos). */
typedef struct {
    unsigned long comparacoes;
    unsigned long trocas;
} Metricas;

#endif
