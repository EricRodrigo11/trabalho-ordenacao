# Cobertura de código — gcov

**Data:** 01/12/2026 · **Ambiente:** Windows 11 / MSYS2 UCRT64 · **Versão:** ordenacao3

## Procedimento

Foi executado `make test` (77 de 77 testes aprovados, conforme terminal) e depois `make coverage`. O Makefile compila os seis algoritmos com `--coverage`, liga o programa de testes, executa-o e gera os arquivos `.gcov` e o [resumo bruto](gcov/resumo.txt).

## Resultados

| Arquivo | Linhas executadas / executáveis | Cobertura | Linhas `#####` e justificativa |
| --- | ---: | ---: | --- |
| [bubble.c](gcov/bubble.c.gcov) | 14/14 | 100.00% | Nenhuma |
| [selection.c](gcov/selection.c.gcov) | 13/13 | 100.00% | Nenhuma |
| [insertion.c](gcov/insertion.c.gcov) | 13/13 | 100.00% | Nenhuma |
| [merge.c](gcov/merge.c.gcov) | 31/33 | 93.94% | 62 e 63: mensagem e retorno em caso de falha de `malloc` |
| [quick.c](gcov/quick.c.gcov) | 30/30 | 100.00% | Nenhuma |
| [heap.c](gcov/heap.c.gcov) | 29/29 | 100.00% | Nenhuma |
| **Total** | **130/132** | **98.48%** | **2 linhas não executadas** |

Cobertura = 130 / 132 × 100 = 98.48%, excedendo a meta de 70% em 28.48 pontos percentuais. A cobertura global é ponderada pelo número de linhas executáveis de cada arquivo, e não a média simples dos seis percentuais.

## Linhas não executadas

Em `src/avancados/merge.c`, linhas 62 e 63:

```c
fprintf(stderr, "mergeSort: memoria insuficiente, vetor nao foi ordenado\n");
return;
```

Essas instruções são executadas apenas se `malloc` retornar `NULL`. Nenhum dos testes provocou essa condição. Não foi realizada injeção de falha de alocação; não se justifica declarar que esse caminho foi testado. O tratamento deve permanecer no código.

## Conclusão

A meta de cobertura de linhas foi atingida. Isso não prova a ausência de defeitos nem cobertura de todos os ramos ou de todas as entradas. Os testes com `qsort` complementam a análise verificando o resultado esperado. A cobertura reportada é somente dos seis algoritmos, não de todo o projeto. A validação complementar em Linux foi executada em 02/12/2026 e confirmou os mesmos percentuais.

**Fontes:** arquivos de [gcov](gcov/), terminal do usuário e [Especificação do trabalho prático](https://lambdageo-edu.github.io/book-estrutura-de-dados/laboratorios/02_trabalho_pratico_ordenacao/), seções 5.2 e 7.2. Redação com apoio de IA, a revisar pela dupla.

## Validação complementar — Linux

O [resumo](linux/gcov/resumo.txt) confirma 98.48% (130/132), com os mesmos percentuais por algoritmo. As mesmas linhas 62 e 63 do [Merge Sort](linux/gcov/merge.c.gcov) não foram executadas. Consulte [validação complementar](validacao-linux.md).
