# Trabalho Prático — Algoritmos de Ordenação em C

## 1. Identificação

- **Integrantes:** Eric Rodrigo Cardoso de Oliveira da Silva e Victor Miguel Fonseca Silva
- **Disciplina:** Estruturas de Dados
- **Professor:** Sergio Souza Costa
- **Avaliação:** Terceira Unidade
- **Organização da dupla:** Formato ideal (equilibrado) — opção 1, porém apenas 1 vai aparecer no vídeo e o outro vai cuidar do roteiro e edicao
- **Repositório:** https://github.com/EricRodrigo11/trabalho-ordenacao
- **Vídeo:** https://drive.google.com/file/d/1tUkFZVhMid6mZqeZ70kxmq51X9fyinFZ/view?usp=sharing

## 2. Objetivo

Implementar e avaliar experimentalmente seis algoritmos de ordenação na linguagem C, utilizando métricas de comparações, trocas, movimentações e tempo de execução.

O projeto inclui testes automatizados, análise de cobertura, profiling e análise estática de código.

## 3. Algoritmos implementados

| Algoritmo | Melhor caso | Caso médio | Pior caso |
|---|---|---|---|
| Bubble Sort | O(n) | O(n²) | O(n²) |
| Selection Sort | O(n²) | O(n²) | O(n²) |
| Insertion Sort | O(n) | O(n²) | O(n²) |
| Merge Sort | O(n log n) | O(n log n) | O(n log n) |
| Quick Sort | O(n log n) | O(n log n) | O(n²) |
| Heap Sort | O(n log n)* | O(n log n) | O(n log n) |

\* Caracterização usual do Heap Sort para chaves distintas.

O Merge Sort utiliza O(n) de memória auxiliar. O Heap Sort implementado utiliza até O(log n) de memória na pilha devido à função recursiva.

## 4. Estrutura do projeto

```text
trabalho-ordenacao/
├── src/
│   ├── basicos/
│   │   ├── bubble.c
│   │   ├── selection.c
│   │   └── insertion.c
│   ├── avancados/
│   │   ├── merge.c
│   │   ├── quick.c
│   │   └── heap.c
│   ├── algoritmos.h
│   ├── metricas.h
│   ├── main.c
│   └── bench.c
├── tests/
│   └── test_basic.c
├── docs/
│   ├── gcov/
│   ├── analise.md
│   ├── cobertura.md
│   ├── cppcheck.md
│   ├── cppcheck_bruto.txt
│   ├── perfil.md
│   ├── perfil_bruto.txt
│   ├── resultados.csv
│   └── uso-ia.md
├── .gitattributes
├── .gitignore
├── Makefile
└── README.md
```

## 5. Ferramentas utilizadas

- Linguagem C — padrão C11;
- GCC;
- GNU Make;
- Git e GitHub;
- Visual Studio Code;
- MSYS2 UCRT64;
- gcov;
- gprof;
- cppcheck.

## 6. Compilação e execução

### 6.1. Linux

Compilar o projeto:

```bash
make
```

Executar um algoritmo:

```bash
./sort_main 1000 bubble
```

Executar os seis algoritmos:

```bash
./sort_main 1000
```

Abrir o menu interativo:

```bash
./sort_main
```

### 6.2. Windows — MSYS2 UCRT64

Os comandos devem ser executados no terminal Bash do MSYS2, integrado ao Visual Studio Code.

Compilar o projeto:

```bash
make
```

Executar um algoritmo:

```bash
./sort_main.exe 1000 bubble
```

Executar os seis algoritmos:

```bash
./sort_main.exe 1000
```

Abrir o menu interativo:

```bash
./sort_main.exe
```

Algoritmos disponíveis: `bubble`, `selection`, `insertion`, `merge`, `quick` e `heap`.

## 7. Comandos do Makefile

| Comando | Finalidade |
|---|---|
| `make` | Compilar o projeto |
| `make test` | Executar os testes automatizados |
| `make coverage` | Analisar a cobertura com gcov |
| `make profile` | Executar o profiling com gprof |
| `make cppcheck` | Realizar a análise estática |
| `make bench` | Executar o benchmark completo |
| `make clean` | Remover executáveis e temporários |

O comando `make clean` preserva a pasta `docs`.

Exemplo de profiling individual:

```bash
make profile N=50000 ALG=bubble
```

Para realizar um novo teste de profiling sem sobrescrever o relatório original:

```bash
make profile PROFILE_REPORT=../perfil_teste.txt
```

O Makefile identifica o Windows e acrescenta automaticamente a extensão `.exe` e a opção `-no-pie` na compilação destinada ao profiling.

## 8. Metodologia experimental

Foram utilizados três tipos de entrada:

- Aleatória;
- Crescente;
- Decrescente.

Tamanhos dos vetores:

- 1000 elementos;
- 5000 elementos;
- 10000 elementos;
- 50000 elementos;
- 500000 elementos, apenas para os algoritmos avançados.

Cada combinação foi executada cinco vezes. O benchmark foi compilado com a opção `-O2`. A semente fixa `srand(42)` permite reproduzir a sequência pseudoaleatória no mesmo ambiente.

Foram realizadas 81 combinações experimentais, totalizando 405 ordenações.

## 9. Resultados obtidos

Resultados registrados no Windows com MSYS2 UCRT64:

| Indicador | Resultado |
|---|---|
| Algoritmos implementados | 6 de 6 |
| Testes automatizados aprovados | 77 de 77 |
| Cobertura dos algoritmos | 98.48% |
| Linhas executadas | 130 de 132 |
| Combinações experimentais | 81 |
| Ordenações experimentais | 405 |
| Falhas de ordenação detectadas | 0 |
| Erros identificados pelo cppcheck | 0 |
| Recomendações de estilo | 19 |
| Mensagens informativas | 5 |

### 9.1. Benchmark — 50000 elementos aleatórios

| Algoritmo | Comparações | Tempo médio (ms) |
|---|---:|---:|
| Bubble Sort | 1249966615 | 1775.400 |
| Selection Sort | 1249975000 | 1979.800 |
| Insertion Sort | 623695763 | 329.400 |
| Merge Sort | 718305 | 2.800 |
| Quick Sort | 883831 | 2.000 |
| Heap Sort | 1409091 | 2.800 |

Os resultados demonstram a vantagem dos algoritmos avançados para grandes volumes de dados nas condições avaliadas.

## 10. Documentação técnica

- [Análise experimental](docs/analise.md)
- [Resultados experimentais — CSV](docs/resultados.csv)
- [Relatório de cobertura](docs/cobertura.md)
- [Evidências do gcov](docs/gcov/)
- [Resumo bruto do gcov](docs/gcov/resumo.txt)
- [Relatório de profiling](docs/perfil.md)
- [Resultado bruto do gprof](docs/perfil_bruto.txt)
- [Relatório de análise estática](docs/cppcheck.md)
- [Resultado bruto do cppcheck](docs/cppcheck_bruto.txt)
- [Documentação do uso de IA](docs/uso-ia.md)
- [Validação em Linux](docs/validacao-linux.md)
- [Evidências experimentais do Linux](docs/linux/)
- [GitHub Actions](https://github.com/EricRodrigo11/trabalho-ordenacao/actions)

## 11. Observações e limitações

No Insertion Sort, as trocas contabilizadas correspondem aos deslocamentos dos elementos. No Merge Sort, correspondem às cópias de volta para o vetor original.

Tempos registrados como 0.000 ms decorrem da resolução do cronômetro, não da ausência de processamento.

No Windows, o gprof apresentou problemas inicialmente. A compilação com `-no-pie` permitiu gerar os dados de profiling, embora permaneçam ressalvas relacionadas às contagens de chamadas de algumas funções.

A análise estática não identificou erros, mas apresentou recomendações de estilo e limitações na análise de ramificações, documentadas no relatório correspondente.

A validação em Linux foi concluída com sucesso no Ubuntu 24.04,
utilizando o GitHub Actions. Todas as etapas de compilação, testes
automatizados, cobertura, profiling, análise estática e benchmark
foram executadas sem falhas de execução.

A cobertura dos algoritmos foi de 98.48% nos dois ambientes.

As evidências experimentais do Windows e do Linux foram
preservadas separadamente na pasta docs.

Consulte o [Relatório de validação em Linux](docs/validacao-linux.md).

## 12. Organização da dupla

A dupla optou pelo formato ideal (equilibrado), correspondente à opção 1 da especificação da atividade.

Eric Rodrigo Cardoso de Oliveira da Silva e Victor Miguel Fonseca Silva dividirão as responsabilidades de desenvolvimento, revisão, testes, documentação e apresentação do trabalho. Ambos participarão do vídeo, dividindo a explicação dos algoritmos, das ferramentas e dos resultados experimentais.

As contribuições de código deverão ser relevantes e registradas por meio de commits reais de cada integrante, respeitando a autoria e as atividades efetivamente realizadas. A divisão efetiva das contribuições será demonstrada pelo histórico do Git. A gravação e publicação do vídeo ainda estão pendentes.

## 13. Uso de inteligência artificial

A inteligência artificial foi utilizada como ferramenta de apoio ao aprendizado, revisão técnica, diagnóstico de erros, interpretação dos resultados e elaboração da documentação.

O registro detalhado está disponível em [Documentação de uso de IA](docs/uso-ia.md).

## 14. Referências

- [Especificação do Trabalho Prático](https://lambdageo-edu.github.io/book-estrutura-de-dados/laboratorios/02_trabalho_pratico_ordenacao/)
- [Ordenação Básica](https://lambdageo-edu.github.io/book-estrutura-de-dados/aulas/12_ordenacao_basica/)
- [Ordenação Avançada](https://lambdageo-edu.github.io/book-estrutura-de-dados/aulas/13_ordenacao_avancada/)
- [Análise Experimental e Ferramentas](https://lambdageo-edu.github.io/book-estrutura-de-dados/aulas/14_analise_experimental/)
