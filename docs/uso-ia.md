# Uso de Ferramentas de IA no Projeto

**Disciplina:** Estruturas de Dados  
**Trabalho prático:** Algoritmos de Ordenação em C  
**Registro atualizado em:** 01/12/2026  
**Versão de referência:** `ordenacao3.zip`, com ajustes posteriores no Makefile e na documentação  
**Integrantes:** Eric Rodrigo Cardoso de Oliveira da Silva e Victor Miguel Fonseca Silva  
**Professor:** Sergio Souza Costa

## Ferramentas Utilizadas

- [x] ChatGPT (OpenAI)
- [ ] GitHub Copilot
- [ ] Claude
- [ ] Gemini
- [ ] Outra: ____________________

O ChatGPT foi utilizado como tutor de programação, apoio à organização do trabalho, fonte de exemplos de código e ferramenta de revisão técnica das versões encaminhadas pelo integrante responsável pelo desenvolvimento. Inicialmente, a dupla optou pelo formato assimétrico (opção 2). Posteriormente, informou a intenção de adotar o formato ideal (equilibrado — opção 1), com divisão das atividades. O planejamento informado prevê que apenas um integrante apareça no vídeo e o outro cuide do roteiro e da edição. A opção 1 exige a participação de ambos na explicação e contribuições relevantes de código de ambos; a proposta de apresentação por apenas um integrante precisa de autorização expressa do professor. Essa autorização e o atendimento aos requisitos de contribuição ainda não foram confirmados. A mudança de planejamento não altera a autoria das contribuições já realizadas.

Este registro contempla as interações com o ChatGPT realizadas por Eric, com início informado em 24/11/2026 e atualização em 01/12/2026. Os episódios detalhados neste documento correspondem às interações de 30/11 e 01/12 disponíveis para revisão; não há confirmação independente das interações anteriores. O eventual uso de outras ferramentas ou conversas de IA pelo outro integrante deve ser acrescentado antes da entrega.

## Como Usamos (exemplos reais)

As solicitações abaixo são transcrições ou trechos de mensagens efetivamente enviadas ao ChatGPT. As mensagens curtas de revisão são identificadas pelo arquivo anexado na ocasião. Os registros distinguem sugestões da IA, ações executadas pelo integrante e verificações ainda pendentes.

| Prompt / Solicitação | O que a IA gerou | O que adaptamos/validamos |
| --- | --- | --- |
| “Chat me ajude com um trabalho de programação” (trecho da solicitação inicial) | Plano de aprendizagem e organização do trabalho, com explicações introdutórias. | Foram fornecidos o enunciado e as aulas do professor para orientar o planejamento. |
| “Vamos começar a configuração passo a passo.” | Instruções de instalação, configuração do GCC, Git, Make e ferramentas de análise, inicialmente considerando o WSL. | O integrante informou que já havia configurado o ambiente Windows com Git, MSYS2 e VS Code. A orientação foi ajustada; permanece a exigência de validação em Linux prevista no enunciado. |
| “Eu quero fazer pelo windows mesmo sem ser pelo wsl” (trecho) | Sugestões de adaptação do Makefile, estrutura de diretórios, `.gitignore`, cabeçalhos `metricas.h` e `algoritmos.h`, esqueletos das funções em C e comandos de compilação. | A versão 3 apresenta os seis algoritmos em arquivos separados, cabeçalhos compartilhados e Makefile. Não foi confirmado quais trechos sugeridos foram copiados literalmente pelo desenvolvedor. |
| “Meu amigo me mandou um arquivo em .c, eu testei no vs code e deu certo, você pode analisar ele e ver se está de acordo com o que o professor pediu?” / “Ta aí o código” (`bubble_sort.c`) | Revisão da lógica do Bubble Sort, métricas, complexidade e organização. A IA sugeriu um trecho adaptado da função `bubbleSort` e a separação entre algoritmo, programa principal e cabeçalhos. | O integrante informou que executou o arquivo original no VS Code. Nas versões seguintes, observou-se a modularização e a adequação dos nomes das funções. |
| “meu amigo pediu pra ver esse arquivo e retornar o feedback” (`ordenacao.zip`) | Primeira revisão do projeto completo: identificação de divergências nos alvos do Makefile, formato e destino do CSV, testes e documentação. Foi produzida uma mensagem de feedback técnico. | A versão 2 passou a utilizar os alvos padronizados, o benchmark com `-O2`, o arquivo `docs/resultados.csv`, o nome `tests/test_basic.c` e o `.gitignore`. |
| “Como eu faço pra testar esse zip Ordenacao no vs code?” e prints do PowerShell e `settings.json` | Orientação para abrir o projeto, usar o perfil MSYS2 UCRT64 no VS Code e preservar a configuração JSON existente. | Terminal UCRT64 configurado e comandos executados pelo integrante no Windows. |
| “o make test eu insiro onde?” e prints de `make test` e `make coverage` | Explicação do uso do terminal e da cobertura de linhas. | Execução local confirmou 77/77 testes e 98.48% de cobertura (130/132 linhas). |
| Prints de `make profile`, `grep`, `head`, `ls` e `gprof --version` | Diagnóstico de extensão `.exe` e relatório sem funções; sugestão de recompilar com `-no-pie`, remover `gmon.out` antigo e gerar o relatório manualmente. | A recompilação foi executada pelo integrante e produziu dados de profiling. Contagens de chamadas atípicas foram identificadas; naquele momento, a automatização e a validação em Linux estavam pendentes. |
| Prints de `make cppcheck` e do relatório bruto | Diagnóstico de comando ausente; orientação de instalação pelo MSYS2 e interpretação de `staticFunction` e `normalCheckLevelMaxBranches`. | O usuário executou a ferramenta; o arquivo bruto confirmou nove arquivos analisados, 19 sugestões de estilo, cinco informações e zero erros/warnings. |
| Print de `make bench` e envio de `docs.zip` | Interpretação dos resultados e elaboração assistida dos relatórios `analise.md`, `cobertura.md`, `perfil.md`, `cppcheck.md` e atualização deste registro, com conferência do CSV e dos arquivos brutos. | A execução local registrou 81 combinações, 405 ordenações e nenhuma falha detectada. Os arquivos brutos foram preservados e os relatórios interpretativos precisam ser revisados pela dupla. |

## Validação & Domínio

- [ ] Compilamos e rodamos todo código gerado ou sugerido.
- [ ] Todos conseguem explicar o funcionamento de cada algoritmo em 2 minutos.
- [ ] Não submetemos blocos inteiros sem revisão linha a linha.

**Evidências e ressalvas:**

- O arquivo inicial `bubble_sort.c` foi executado no VS Code, conforme informado pelo integrante responsável pela apresentação.
- As versões do projeto foram encaminhadas ao ChatGPT para revisão técnica. Em 01/12/2026, a execução de `make test` da terceira versão no ambiente de apoio confirmou 77/77 testes aprovados. Esse resultado não substitui a execução e a conferência dos resultados pela dupla.
- Os testes da terceira versão utilizam `qsort` como referência, permitindo verificar tanto a ordenação quanto a preservação dos elementos originais.
- As caixas acima permanecem desmarcadas até que os integrantes confirmem pessoalmente a compilação, a revisão do código e o domínio dos seis algoritmos.
- A execução local no Windows/MSYS2 foi confirmada pelos prints e pelos arquivos de `docs.zip`: 77/77 testes, 98.48% de cobertura, 405 ordenações sem falhas de ordem detectadas e cppcheck sem diagnósticos `error` ou `warning` (19 de estilo e 5 informativos).
- O profiling foi inicialmente gerado manualmente após ajuste com `-no-pie`. Posteriormente, a regra `make profile` foi corrigida e testada no Windows, utilizando um relatório alternativo fora do repositório para preservar os resultados originais. As contagens de chamadas continuam apresentando inconsistências e não devem ser interpretadas como medidas confiáveis.
- A compilação e os 77 testes foram repetidos com sucesso na pasta definitiva do repositório. A inspeção local confirmou dois commits existentes e arquivos ainda não versionados; o histórico remoto completo e as contribuições efetivas de ambos ainda precisam ser conferidos.
- A mudança para a opção 1 foi comunicada, mas a participação de ambos na explicação do vídeo e os commits relevantes de cada integrante ainda não foram comprovados. Não se deve atribuir a um integrante código produzido pelo outro.
- A versão final em Linux, a verificação completa do histórico Git, a revisão linha a linha e o domínio dos algoritmos pelos dois integrantes continuam pendentes de confirmação. Os dados medidos em ambiente de apoio não devem ser apresentados como se fossem medições realizadas nos computadores da dupla.
- Os relatórios Markdown foram redigidos com apoio do ChatGPT com base nas evidências reais; nenhum resultado bruto foi modificado. A dupla deve revisar os relatórios e complementar este registro com eventual uso de IA pelo integrante desenvolvedor.

## Reflexão Final

A IA auxiliou na compreensão dos conceitos de programação e na identificação de inconsistências entre o código e o enunciado.  
As orientações iniciais sobre o ambiente precisaram ser revistas após a definição do uso do Windows com MSYS2, sem eliminar a necessidade de validação em Linux.  
A revisão dos testes mostrou que verificar apenas a ordenação e a soma não assegura a preservação dos elementos. A investigação do gprof também mostrou a necessidade de verificar a qualidade dos relatórios, não apenas sua existência.  
O uso de IA, portanto, serviu como apoio à revisão e ao aprendizado, sem substituir a conferência dos resultados e o domínio do código pelos integrantes.

---

## Referências

- [Especificação do Trabalho Prático](https://lambdageo-edu.github.io/book-estrutura-de-dados/laboratorios/02_trabalho_pratico_ordenacao/)
- [Ordenação Básica](https://lambdageo-edu.github.io/book-estrutura-de-dados/aulas/12_ordenacao_basica/)
- [Ordenação Avançada](https://lambdageo-edu.github.io/book-estrutura-de-dados/aulas/13_ordenacao_avancada/)
- [Análise Experimental e Ferramentas](https://lambdageo-edu.github.io/book-estrutura-de-dados/aulas/14_analise_experimental/)
