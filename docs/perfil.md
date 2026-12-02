# Profiling — gprof

**Data:** 01/12/2026 · **Ambiente:** Windows 11 / MSYS2 UCRT64 · **Versão:** ordenacao3

## 1. Procedimento e dificuldade encontrada

O comando `make profile` foi tentado com N=20000 e ALG vazio (todos os algoritmos). A compilação e a execução ocorreram, mas o `gprof` não encontrou `sort_main_pg` porque o executável gerado no Windows tinha extensão `.exe`. Após indicar o arquivo correto, o relatório ainda não apresentava funções. O `gmon.out` existia (5.9 KB), e a versão reportada do GNU gprof (Binutils) era 2.47.20260726.

Com apoio do ChatGPT, foi realizada uma recompilação manual com `-no-pie` e nome explícito do executável. Comandos efetivamente utilizados:

```bash
gcc -std=c11 -Wall -Wextra -O0 -g -pg -no-pie src/main.c src/basicos/*.c src/avancados/*.c -o sort_main_pg.exe
rm -f gmon.out
./sort_main_pg.exe 20000
gprof ./sort_main_pg.exe gmon.out > docs/perfil_bruto.txt
head -n 25 docs/perfil_bruto.txt
```

O relatório passou a mostrar funções e amostras. Isso demonstra uma solução prática no ambiente testado, sem estabelecer a causa interna exata. O Makefile da V3 permanece sem essa adaptação; `make profile` não foi revalidado automaticamente no Windows.

## 2. Flat profile obtido

```text
Flat profile:

Each sample counts as 0.01 seconds.
  %   cumulative   self              self     total           
 time   seconds   seconds    calls  ms/call  ms/call  name    
 53.62      0.37     0.37        1   370.00   370.00  bubbleSort
 26.09      0.55     0.18   278450     0.00     0.00  selectionSort
 18.84      0.68     0.13        1   130.00   130.00  insertionSort
  1.45      0.69     0.01                             _mcount_private
  0.00      0.69     0.00    59999     0.00     0.00  heapSort
  0.00      0.69     0.00    15057     0.00     0.00  mergeSort
  0.00      0.69     0.00        6     0.00     0.00  esta_ordenado
  0.00      0.69     0.00        6     0.00    83.33  executar
  0.00      0.69     0.00        6     0.00    83.33  ordenar
  0.00      0.69     0.00        1     0.00     0.00  cabecalho
  0.00      0.69     0.00        1     0.00   500.00  modo_terminal
  0.00      0.69     0.00        1     0.00     0.00  quickSort
```

Fonte integral: [perfil_bruto.txt](perfil_bruto.txt).

## 3. Interpretação

| Função | Percentual amostrado | Tempo próprio amostrado (s) |
| --- | ---: | ---: |
| bubbleSort | 53.62% | 0.37 |
| selectionSort | 26.09% | 0.18 |
| insertionSort | 18.84% | 0.13 |
| _mcount_private | 1.45% | 0.01 |
| heapSort | 0.00% | 0.00 |
| mergeSort | 0.00% | 0.00 |
| quickSort | 0.00% | 0.00 |

Os três básicos concentram 98.55% do tempo amostrado, o que é compatível qualitativamente com seu crescimento quadrático em entradas aleatórias. O tempo próprio (`self seconds`) contabiliza a função em si; o tempo cumulativo soma as linhas anteriores e a corrente. `_mcount_private` está associado à instrumentação do profiling, não é um algoritmo de ordenação.

O programa principal registrou 580.000, 280.000, 211.000, 3.000, 1.000 e 4.000 ms para Bubble, Selection, Insertion, Merge, Quick e Heap, respectivamente, na execução instrumentada. Os seis resultados foram indicados como ordenados. Esses tempos não são diretamente comparáveis com o benchmark compilado com `-O2`, nem com o total amostrado de 0.69 s do gprof.

O intervalo amostral é 0.01 s (10 ms). Os avançados executaram em poucos milissegundos e podem não receber amostras. O mesmo fenômeno pode ocorrer com 50000 elementos, embora este perfil seja de 20000 e não constitua medição de 50000. Um experimento futuro pode isolar cada avançado e aumentar N ou as repetições.

## 4. Ressalvas de confiabilidade

O relatório atribui 278450 chamadas a `selectionSort`, 59999 a `heapSort` e 15057 a `mergeSort`. Esses números não correspondem às chamadas externas dessas funções no programa principal, que invoca cada algoritmo uma vez neste experimento. Funções auxiliares recursivas também não aparecem separadamente no perfil. Portanto, os contadores de chamadas, o grafo de chamadas e os valores de tempo por chamada não são confiáveis para conclusões quantitativas. Pode haver atribuição inadequada de símbolos no ambiente Windows; a causa não foi confirmada.

A análise do tempo amostrado deve ser tratada como indicativa, não como validação integral do profiler. A validação de `make profile` em Linux foi realizada em 02/12/2026, com resultados apresentados na seção 5. Não foram fabricados dados nem substituídas as medições do usuário.

**Fontes:** [perfil_bruto.txt](perfil_bruto.txt), capturas do terminal, `src/main.c`, Makefile da V3 e [Especificação do trabalho prático](https://lambdageo-edu.github.io/book-estrutura-de-dados/laboratorios/02_trabalho_pratico_ordenacao/), seções 5.3 e 7.2. Redação com apoio de IA, a revisar pela dupla.

## 5. Validação complementar — Linux

O [gprof do Linux](linux/perfil_bruto.txt) registrou 1.07 s amostrado (intervalo 0.01 s), Bubble 49.53%, Selection 28.97%, Insertion 20.56% e `descer` 0.93%. Cada função pública recebeu uma chamada; o grafo distingue as funções recursivas. Os três básicos somam 99.06% dos percentuais exibidos. Os tempos nulos por amostragem não são tempos reais nulos. O relatório Linux é a referência preferencial para as chamadas e o grafo. A correção do Makefile também foi validada em Windows com relatório alternativo. Consulte [validação complementar](validacao-linux.md).
