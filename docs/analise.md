# Análise experimental dos algoritmos de ordenação

**Data dos experimentos:** 01/12/2026  
**Projeto:** `ordenacao3.zip`  
**Ambiente medido:** Windows 11, MSYS2 UCRT64, GCC (versão não registrada), VS Code. Modelo de CPU, RAM e versão do GCC não foram fornecidos.

## 1. Metodologia e tabela-resumo

O `src/bench.c` gera entradas aleatórias (`rand() % 1000`, semente 42), crescentes (`0` a `n-1`) e decrescentes (`n` a `1`). Cada combinação usa uma mesma entrada original, copiada antes de cada ordenação. São cinco repetições, com reinicialização das métricas. A compilação do benchmark usa `-std=c11 -Wall -Wextra -O2`. O intervalo medido com `clock()` inclui a chamada de ordenação, excluindo geração, cópia inicial e verificação posterior. O CSV contém a média aritmética dos cinco tempos, em ms, e os contadores da última repetição (não a soma nem a média dos contadores). Como as entradas e algoritmos são determinísticos no mesmo ambiente, espera-se que os contadores se repitam.

Foram conferidos 81 registros únicos, 82 linhas com cabeçalho, todos os tamanhos e tipos esperados, sem valores negativos. O terminal registrou 405 ordenações e zero combinações com falha de ordenação. O benchmark verifica ordem crescente; a preservação dos elementos é verificada separadamente por `make test` com `qsort` (77/77 testes no Windows). O [CSV original](resultados.csv) contém os dados completos.

### 1.1 Entradas com 50000 elementos

| Algoritmo | Tipo | Tempo médio (ms) | Comparações | Trocas/movimentações |
| --- | --- | ---: | ---: | ---: |
| bubble | aleatoria | 1775.400 | 1249966615 | 623645777 |
| selection | aleatoria | 1979.800 | 1249975000 | 49935 |
| insertion | aleatoria | 329.400 | 623695763 | 623645777 |
| merge | aleatoria | 2.800 | 718305 | 784464 |
| quick | aleatoria | 2.000 | 883831 | 233217 |
| heap | aleatoria | 2.800 | 1409091 | 736830 |
| bubble | crescente | 0.000 | 49999 | 0 |
| selection | crescente | 1971.800 | 1249975000 | 0 |
| insertion | crescente | 0.000 | 49999 | 0 |
| merge | crescente | 1.000 | 401952 | 784464 |
| quick | crescente | 0.400 | 750015 | 0 |
| heap | crescente | 2.000 | 1455438 | 773304 |
| bubble | decrescente | 988.400 | 1249975000 | 1249975000 |
| selection | decrescente | 1972.800 | 1249975000 | 25000 |
| insertion | decrescente | 656.600 | 1249975000 | 1249975000 |
| merge | decrescente | 0.800 | 382512 | 784464 |
| quick | decrescente | 0.400 | 750028 | 25000 |
| heap | decrescente | 2.200 | 1366047 | 698892 |

### 1.2 Entradas com 500000 elementos (somente avançados)

| Algoritmo | Tipo | Tempo médio (ms) | Comparações | Trocas/movimentações |
| --- | --- | ---: | ---: | ---: |
| merge | aleatoria | 29.200 | 8836029 | 9475712 |
| quick | aleatoria | 19.000 | 10910243 | 3129140 |
| heap | aleatoria | 35.000 | 17389314 | 9018496 |
| merge | crescente | 10.600 | 4783216 | 9475712 |
| quick | crescente | 3.200 | 9000018 | 0 |
| heap | crescente | 27.200 | 17837785 | 9355700 |
| merge | decrescente | 10.000 | 4692496 | 9475712 |
| quick | decrescente | 3.200 | 9000034 | 250000 |
| heap | decrescente | 26.400 | 16977997 | 8668450 |

## 2. Critério de contagem de operações

| Algoritmo | Comparações | Trocas/movimentações |
| --- | --- | --- |
| Bubble | Comparações entre vizinhos | Uma por troca de dois vizinhos |
| Selection | Comparações na busca do menor | Uma por troca efetiva de posições distintas |
| Insertion | Comparações de um elemento com a chave | Um deslocamento à direita; a escrita final da chave não conta |
| Merge | Comparações entre elementos das duas metades | Uma por cópia do vetor auxiliar de volta ao original; a cópia para o auxiliar não conta |
| Quick | Comparações de elementos com o pivô, incluindo as que encerram cada busca | Uma por troca de posições distintas, inclusive se os valores forem iguais |
| Heap | Comparações de filhos existentes com o maior candidato | Uma por troca durante ajuste do heap ou extração da raiz |

São contagens de comparações entre chaves, não de condições de controle. A coluna `trocas` representa convenções distintas; não equivale a uma medida uniforme de escritas ou custo de memória.

## 3. Comparação com a teoria

| Algoritmo | Melhor caso | Caso médio | Pior caso | Memória auxiliar da implementação |
| --- | --- | --- | --- | --- |
| Bubble | O(n) | O(n²) | O(n²) | O(1) |
| Selection | O(n²) | O(n²) | O(n²) | O(1) |
| Insertion | O(n) | O(n²) | O(n²) | O(1) |
| Merge | O(n log n) | O(n log n) | O(n log n) | O(n) |
| Quick | O(n log n) | O(n log n) | O(n²) | O(log n) em partições equilibradas; O(n) no pior caso |
| Heap | O(n log n)* | O(n log n) | O(n log n) | O(log n) de pilha recursiva |

\* Caracterização usual para chaves distintas; nesta implementação, todos os elementos iguais permitem O(n).

Os algoritmos básicos percorrem repetidamente partes do vetor, o que pode produzir um número quadrático de operações. Merge e Quick (quando equilibrado) dividem o problema em subproblemas; Heap realiza extrações e ajustes de altura logarítmica. A complexidade é uma ordem de crescimento, não uma previsão exata de segundos.

### 3.1 Crescimento de 10000 para 50000 (entrada aleatória)

| Algoritmo | 10000 (ms) | 50000 (ms) | Razão medida | Referência de crescimento |
| --- | ---: | ---: | ---: | ---: |
| bubble | 34.400 | 1775.400 | 51.61× | 25× |
| selection | 79.200 | 1979.800 | 25.00× | 25× |
| insertion | 12.800 | 329.400 | 25.73× | 25× |
| merge | 0.600 | 2.800 | 4.67× | 5.87× |
| quick | 0.400 | 2.000 | 5.00× | 5.87× |
| heap | 0.400 | 2.800 | 7.00× | 5.87× |

Para um crescimento quadrático ideal, o fator esperado é 5² = 25. Para n log n, a razão é 5 log(50000)/log(10000) ≈ 5.87. O Selection e o Insertion se aproximam da referência quadrática. Os avançados apresentam fatores próximos da referência log-linear, ressalvada a baixa resolução das medições. O Bubble cresceu mais que o esperado.

### 3.2 Efeito da entrada

- **Insertion:** em 50000 elementos crescentes, realiza 49999 comparações e zero deslocamentos. O tempo médio registrado foi 0.000 ms. Em ordem decrescente, faz 1249975000 comparações e deslocamentos, com 656.600 ms.
- **Bubble:** na entrada crescente, a parada antecipada reduz a contagem a 49999 comparações e zero trocas. Na decrescente, realiza 1249975000 comparações e trocas. Na aleatória, realiza 1249966615 comparações e 623645777 trocas.
- **Quick:** escolhe o elemento central como pivô. Para 50000 elementos, as entradas crescente e decrescente tiveram 0.400 ms, contra 2.000 ms na aleatória (5×). A escolha do pivô favorece partições equilibradas nessas entradas, que não são necessariamente o pior caso desta implementação.
- **Selection:** com 50000 elementos, realiza 1249975000 comparações em todos os tipos, conforme n(n-1)/2. Na aleatória, faz 49935 trocas, contra 623645777 do Bubble (aproximadamente 12489 vezes menos trocas), mas o tempo foi maior: 1979.800 ms contra 1775.400 ms. Poucas trocas não garantem menor tempo.

## 4. Desvios e hipóteses

1. O Bubble aleatório cresceu 51.61× em tempo, embora as comparações tenham aumentado cerca de 25×. Possíveis fatores são a previsibilidade dos desvios condicionais, padrões de acesso à memória/cache e custos constantes. O vetor aleatório demorou mais que o decrescente em 50000 elementos, apesar de menos trocas. A entrada decrescente pode apresentar decisões de troca mais previsíveis. São hipóteses, não causas experimentalmente isoladas.
2. O Selection ficou mais lento que o Bubble na entrada aleatória de 50000 elementos, mesmo com muito menos trocas. O custo do laço de busca, os acessos aos índices e a otimização do compilador podem explicar a diferença. Não foram coletados contadores de hardware para confirmar.
3. Quick, Merge e Heap não têm tempos iguais apesar da ordem log-linear usual. Em 500000 aleatórios, Quick levou 19.000 ms, Merge 29.200 ms e Heap 35.000 ms. Heap realizou mais comparações (17389314) que Quick (10910243). Merge tem custo de alocação e cópias; Heap tem acessos menos sequenciais. Esses fatores são explicações plausíveis, não provas isoladas.
4. Existem 23 tempos de 0.000 ms no CSV, compatíveis com a granularidade do cronômetro, não com execução instantânea. Não se calcula razão com denominador zero. O Insertion é útil em vetores pequenos ou quase ordenados por seu baixo custo constante e comportamento linear no melhor caso, apesar do pior caso quadrático.

## 5. Conclusão e limitações

O Quick foi o mais rápido nos três tipos de entrada com 500000 elementos neste experimento. Não é uma garantia universal: o desempenho depende das entradas, da implementação e do ambiente. Para entradas crescentes, Bubble e Insertion são especialmente eficientes. O Merge oferece crescimento previsível e estabilidade, com memória auxiliar linear. O Heap oferece limite O(n log n) no pior caso sem vetor auxiliar linear.

Os valores são médias de cinco execuções; não há tempos individuais nem desvio-padrão registrados. A semente fixa garante repetibilidade no mesmo ambiente, mas a implementação de `rand()` pode variar entre bibliotecas C. A faixa aleatória de 0 a 999 implica muitas chaves repetidas para vetores grandes. Os resultados não devem ser generalizados para qualquer distribuição. As medições originais deste relatório são de Windows/MSYS2. A validação complementar em Linux foi executada em 02/12/2026, conforme seção 6.

**Fontes:** [resultados.csv](resultados.csv), `src/bench.c`, os seis arquivos de implementação da V3 e [Especificação do trabalho prático](https://lambdageo-edu.github.io/book-estrutura-de-dados/laboratorios/02_trabalho_pratico_ordenacao/), seção 6.5. Relatório elaborado com apoio do ChatGPT; revisão e compreensão pela dupla pendentes.

## 6. Validação complementar em Linux — 02/12/2026

O GitHub Actions (Ubuntu 24.04) concluiu o benchmark. Foram conferidos 81 registros únicos e as 405 ordenações previstas.

| Algoritmo | Windows (ms) | Linux (ms) | Comparações Linux | Crescimento Linux 10000 → 50000 |
| --- | ---: | ---: | ---: | ---: |
| Bubble | 1775.400 | 4824.385 | 1249968445 | 25.51 |
| Selection | 1979.800 | 2730.833 | 1249975000 | 25.09 |
| Insertion | 329.400 | 345.603 | 627363100 | 24.64 |
| Merge | 2.800 | 2.901 | 718023 | 5.31 |
| Quick | 2.000 | 2.027 | 918783 | 5.00 |
| Heap | 2.800 | 3.897 | 1409243 | 5.92 |

Entrada aleatória, 50000 elementos. A comparação entre ambientes não isola o efeito do sistema operacional. A diferença de `rand()` pode alterar os contadores. Consulte [CSV Linux](linux/resultados.csv) e [validação complementar](validacao-linux.md).
