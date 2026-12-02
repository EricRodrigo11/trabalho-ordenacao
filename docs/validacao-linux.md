# Validação complementar em Linux

**Data:** 02/12/2026  
**Ambiente:** Ubuntu 24.04, GitHub Actions, workflow `validacao-linux.yml`, execução #1, commit `5ff0164` (identificador abreviado observado na interface).  
**Evidências:** [arquivos brutos do Linux](linux/), preservados separadamente dos resultados originais do Windows.

## 1. Execução

O workflow executou `make clean`, `make all`, `make test`, `make coverage`, `make profile`, `make cppcheck` e `make bench`, seguido do upload dos artefatos. As capturas do GitHub mostram sucesso do job em 2 min 21 s; o benchmark levou 2 min 03 s. O log detalhado de testes não integra o ZIP: o sucesso do alvo foi observado, mas a contagem de 77 testes em Linux não foi recontada diretamente neste artefato. No Windows, 77/77 foram confirmados anteriormente. A aceitação de uma VM hospedada como ambiente para entrega deve ser confirmada com o professor se houver exigência de execução local.

## 2. Benchmark

O [CSV](linux/resultados.csv) contém 81 registros de dados, 81 chaves únicas (algoritmo, tipo, tamanho), sem combinações ausentes ou excedentes e sem valores numéricos negativos ou não finitos. Pela metodologia de cinco repetições, são 405 ordenações. O job teve sucesso; no código V3, `make bench` retorna erro se alguma combinação falhar na verificação de ordem. O CSV não inclui coluna de aprovação, portanto a conclusão de ausência de falhas de ordem depende também do sucesso do comando. O teste com `qsort` complementa essa verificação.

| Algoritmo | Windows (ms) | Linux (ms) | Comparações Linux | Crescimento Linux 10000 → 50000 |
| --- | ---: | ---: | ---: | ---: |
| Bubble | 1775.400 | 4824.385 | 1249968445 | 25.51 |
| Selection | 1979.800 | 2730.833 | 1249975000 | 25.09 |
| Insertion | 329.400 | 345.603 | 627363100 | 24.64 |
| Merge | 2.800 | 2.901 | 718023 | 5.31 |
| Quick | 2.000 | 2.027 | 918783 | 5.00 |
| Heap | 2.800 | 3.897 | 1409243 | 5.92 |

Entrada aleatória de 50000 elementos. Os fatores observados para os básicos se aproximam de 25 (quadrático); os avançados ficam próximos da referência n log n, cerca de 5.87. Os valores de `rand()` podem variar por biblioteca C apesar da semente 42; o hardware, o compilador e o cronômetro também diferem. Não se trata de um experimento controlado para atribuir diferenças ao sistema operacional.

### Linux: 500000 elementos, tempo médio (ms)

| Algoritmo | Aleatória | Crescente | Decrescente |
| --- | ---: | ---: | ---: |
| Merge | 30.575 | 8.836 | 9.817 |
| Quick | 21.554 | 3.477 | 3.746 |
| Heap | 49.246 | 24.438 | 26.779 |

O Quick teve o menor tempo nos três tipos de entrada nesse experimento. Não é uma garantia universal.

## 3. Cobertura

O [resumo gcov](linux/gcov/resumo.txt) confirma 130/132 linhas (98.48%). Bubble, Selection, Insertion, Quick e Heap: 100%; Merge: 31/33 (93.94%). As linhas 62 e 63 de [merge.c.gcov](linux/gcov/merge.c.gcov) tratam falha de alocação, não exercitada. A meta de 70% foi superada em 28.48 pontos percentuais.

## 4. Profiling

O [relatório gprof](linux/perfil_bruto.txt) apresenta 1.07 s amostrado e intervalo de 0.01 s. Bubble 49.53% (0.53 s), Selection 28.97% (0.31 s), Insertion 20.56% (0.22 s), `descer` 0.93% (0.01 s). Os três básicos somam 99.06% dos percentuais exibidos. Cada uma das seis funções públicas foi chamada uma vez; `intercalar` apresenta 19999 chamadas e o grafo discrimina chamadas recursivas de `descer`, `merge_recursivo` e `quick_recursivo`. Os tempos de 0.00 s não significam ausência de processamento. O relatório Linux é a referência preferencial para interpretar o grafo e as chamadas; o relatório Windows permanece como registro histórico com ressalvas.

## 5. Análise estática

O [relatório cppcheck](linux/cppcheck_bruto.txt) registra 9/9 arquivos analisados, sem diagnósticos `error`, `warning`, `style` ou `information`. No Windows foram 19 de estilo e 5 informativos. A versão exata do cppcheck no runner não consta deste ZIP; diferenças de versão/configuração são hipóteses, não causas comprovadas. Ausência de diagnósticos não demonstra ausência de defeitos.

## 6. Limites e conclusão

A execução automatizada e as evidências sustentam a compatibilidade técnica do projeto em Windows e Linux. Não foram coletados dados individuais das cinco repetições, versão exata de todas as ferramentas, CPU/RAM nem o log integral do job neste pacote. A revisão linha a linha e o domínio do código pela dupla, a conformidade com a modalidade de apresentação e a aceitação do ambiente remoto pelo professor permanecem questões distintas da validação técnica.

Relatório redigido com apoio do ChatGPT, a revisar pelos integrantes. Nenhum arquivo bruto foi alterado.
