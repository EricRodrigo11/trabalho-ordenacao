# Uso de Ferramentas de IA no Projeto

**Disciplina:** Estruturas de Dados  
**Trabalho prático:** Algoritmos de Ordenação em C  
**Registro atualizado em:** 02/12/2026  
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

Este registro contempla as interações com o ChatGPT realizadas por Eric, com início informado em 24/11/2026 e atualização em 02/12/2026. Os episódios detalhados neste documento correspondem às interações de 30/11 a 02/12 disponíveis para revisão; não há confirmação independente das interações anteriores. O eventual uso de outras ferramentas ou conversas de IA pelo outro integrante deve ser acrescentado antes da entrega.

## Como Usamos (exemplos reais)

As solicitações abaixo são transcrições ou trechos de mensagens efetivamente enviadas ao ChatGPT. As mensagens curtas de revisão são identificadas pelo arquivo anexado na ocasião. Os registros distinguem sugestões da IA, ações executadas pelo integrante e verificações ainda pendentes.

| Prompt / Solicitação | O que a IA gerou | O que adaptamos/validamos |
| --- | --- | --- |
| “Chat me ajude com um trabalho de programação” (trecho da solicitação inicial) | Plano de aprendizagem e organização do trabalho, com explicações introdutórias. | Foram fornecidos o enunciado e as aulas do professor para orientar o planejamento. |
| “Vamos começar a configuração passo a passo.” | Instruções de instalação, configuração do GCC, Git, Make e ferramentas de análise, inicialmente considerando o WSL. | O integrante informou que já havia configurado o ambiente Windows com Git, MSYS2 e VS Code. A orientação foi ajustada; permanece a exigência de validação em Linux prevista no enunciado. |
| “Eu quero fazer pelo windows mesmo sem ser pelo wsl” (trecho) | Sugestões de adaptação do Makefile, estrutura de diretórios, `.gitignore`, cabeçalhos `metricas.h` e `algoritmos.h`, esqueletos das funções em C e comandos de compilação. | A versão 3 apresenta os seis algoritmos em arquivos separados, cabeçalhos compartilhados e Makefile. Não foi confirmado quais trechos sugeridos foram copiados literalmente pelo desenvolvedor. |
| “Meu colega desenvolverá o código e eu apresentarei todo o vídeo. Vamos seguir a opção 2 do professor.” | Roteiro de estudos, explicações sobre algoritmos, variáveis, vetores e exercícios de fixação. | Foi definida inicialmente a divisão assimétrica das responsabilidades, posteriormente revista pela dupla. |
| “Meu amigo me mandou um arquivo em .c, eu testei no vs code e deu certo, você pode analisar ele e ver se está de acordo com o que o professor pediu?” / “Ta aí o código” (`bubble_sort.c`) | Revisão da lógica do Bubble Sort, métricas, complexidade e organização. A IA sugeriu um trecho adaptado da função `bubbleSort` e a separação entre algoritmo, programa principal e cabeçalhos. | O integrante informou que executou o arquivo original no VS Code. Nas versões seguintes, observou-se a modularização e a adequação dos nomes das funções. |
| “meu amigo pediu pra ver esse arquivo e retornar o feedback” (`ordenacao.zip`) | Primeira revisão do projeto completo: identificação de divergências nos alvos do Makefile, formato e destino do CSV, testes e documentação. Foi produzida uma mensagem de feedback técnico. | A versão 2 passou a utilizar os alvos padronizados, o benchmark com `-O2`, o arquivo `docs/resultados.csv`, o nome `tests/test_basic.c` e o `.gitignore`. |
| “Agora esse” (`ordenacao2.zip`) | Segunda revisão: identificação de uma regressão nos testes, que verificavam a ordenação e a soma dos elementos. A IA explicou, com um contraexemplo, por que isso não garante a preservação do vetor e recomendou recuperar a comparação com `qsort`. Também sugeriu ampliar os casos de teste e parametrizar o profiling. | Na versão 3, os testes voltaram a comparar os elementos com `qsort`, passaram a incluir vetores com 10.000 elementos e o profiling recebeu `-O0` e parâmetros `N` e `ALG`. |
| “Agora esse” (`ordenacao3.zip`) | Terceira revisão: avaliação dos testes, cobertura, profiling e pendências da documentação. | A inspeção dos arquivos confirmou as alterações acima. Uma nova execução de `make test` em uma cópia do projeto, no ambiente de apoio do ChatGPT, confirmou 77 testes aprovados de 77 executados. A validação final pela dupla permanece necessária. |
| “Você pode fazer essa Documentação de uso de IA?” | Elaboração deste documento Markdown com base no modelo do professor e no histórico real das interações. | O registro deve ser revisado pelos dois integrantes, complementado com eventuais outras utilizações de IA e incluído no repositório. |
| “Como eu faço pra testar esse zip Ordenacao3 no vs code?” e prints do PowerShell e `settings.json` | Orientação para abrir o projeto, usar o perfil MSYS2 UCRT64 no VS Code e preservar a configuração JSON existente. | Terminal UCRT64 configurado e comandos executados pelo integrante no Windows. |
| “o make test eu insiro onde?” e prints de `make test` e `make coverage` | Explicação do uso do terminal e da cobertura de linhas. | Execução local confirmou 77/77 testes e 98.48% de cobertura (130/132 linhas). |
| Prints de `make profile`, `grep`, `head`, `ls` e `gprof --version` | Diagnóstico de extensão `.exe` e relatório sem funções; sugestão de recompilar com `-no-pie`, remover `gmon.out` antigo e gerar o relatório manualmente. | A recompilação foi executada pelo integrante e produziu dados de profiling. Contagens de chamadas atípicas foram identificadas; naquele momento, a automatização e a validação em Linux estavam pendentes. |
| Prints de `make cppcheck` e do relatório bruto | Diagnóstico de comando ausente; orientação de instalação pelo MSYS2 e interpretação de `staticFunction` e `normalCheckLevelMaxBranches`. | O usuário executou a ferramenta; o arquivo bruto confirmou nove arquivos analisados, 19 sugestões de estilo, cinco informações e zero erros/warnings. |
| Print de `make bench` e envio de `docs.zip` | Interpretação dos resultados e elaboração assistida dos relatórios `analise.md`, `cobertura.md`, `perfil.md`, `cppcheck.md` e atualização deste registro, com conferência do CSV e dos arquivos brutos. | A execução local registrou 81 combinações, 405 ordenações e nenhuma falha detectada. Os arquivos brutos foram preservados e os relatórios interpretativos precisam ser revisados pela dupla. |
| “Colei o arquivo, mas não pediu pra substituir nada, posso apagar o que já estava na pasta?” e prints do explorador do VS Code | Orientação para conferir a estrutura de diretórios, preservar os arquivos de evidência e identificar a pasta vinculada ao Git. | O integrante organizou a versão 3 e a documentação na raiz de `trabalho-ordenacao`, sem excluir a pasta `.git`, e conservou uma cópia de segurança conforme as orientações. |
| “o git status deu erro, retornou command not found” e prints de `git status`, `git remote -v` e `git log` | Diagnóstico da ausência do Git no terminal UCRT64, instruções de instalação e comandos de inspeção e reorganização do repositório. | O Git 2.56.1 foi instalado no MSYS2. Os prints mostraram a raiz do repositório, o remoto configurado e dois commits locais existentes. Os arquivos novos e modificados ainda não estavam versionados nos prints apresentados. Não foi realizado envio ao GitHub nesta etapa. |
| Prints de `make`, `make test` e `git status --short --untracked-files=all` | Conferência da compilação na pasta definitiva e dos arquivos elegíveis para versionamento. | A compilação foi concluída e os 77 testes passaram novamente. Os seis arquivos `.gcov` e os relatórios apareceram na lista de arquivos novos; os executáveis não apareceram nessa lista. |
| Prints de `cat Makefile` e “Quando pesquisei o N = 20000, não aconteceu nada” | Proposta de alteração do alvo `profile` para distinguir Windows e Linux, usar `-no-pie` no Windows, incluir a extensão `.exe`, remover `gmon.out` antigo e permitir um relatório alternativo via `PROFILE_REPORT`. Instruções para substituir o bloco no editor. | Eric aplicou a alteração e executou `make profile PROFILE_REPORT=../perfil_teste_windows.txt`. O teste gerou um relatório com os seis algoritmos e preservou `docs/perfil_bruto.txt`. A nova regra foi validada no Windows; sua execução final em Linux estava pendente naquele momento. As contagens de chamadas do gprof ainda apresentam inconsistências. |
| “Finalize o README.md com essas informações.” | Elaboração do README com identificação, instruções, metodologia, resultados, links para os relatórios e limitações. | Os nomes e a identificação foram fornecidos pelo integrante, que substituiu o arquivo local e apresentou um print da versão atualizada. O link do vídeo permanece pendente. |
| “Na modalidade, coloque a opção 1, eu e meu colega resolvemos fazer meio a meio mesmo” | Atualização do README para refletir a intenção de adotar o formato equilibrado e orientação sobre os requisitos de participação e autoria. | A dupla informou a mudança de planejamento. Em seguida, o integrante acrescentou ao README que apenas um apareceria no vídeo e o outro cuidaria do roteiro e da edição. A conformidade dessa proposta com a opção 1 depende da participação efetiva na explicação ou de autorização do professor, ainda não confirmada. |
| “Alterei algumas coisas no readme, mas deu tudo certo” e envio do conteúdo de `docs/uso-ia.md` | Revisão de coerência entre README e documentação de IA e atualização do presente registro, incluindo as atividades posteriores à geração dos relatórios. | A versão atualizada deve ser revisada pela dupla antes do versionamento, especialmente quanto à modalidade, à autoria e à eventual utilização de IA por Victor. |

| “organização dos commits” e “Como meu colega tem que fazer o commit dele?” | Orientações de Git, configuração da autoria, publicação de contribuições reais e integração em clone separado. | Os prints confirmaram publicação da documentação por Eric, dos códigos por Victor e dos commits de Makefile e README por Eric. Não houve orientação para falsificar histórico. |
| Prints do terminal travado e da publicação pelo PowerShell | Diagnóstico de autenticação, orientação de uso do Git para Windows e saída do visualizador de histórico. | O push foi concluído e o arquivo local acidental foi removido, conforme informado pelo integrante. |
| Prints da aba Actions, criação de `validacao-linux.yml` e “Não tem código” | Fornecimento do workflow YAML e explicação de cada etapa para executar os alvos Make em Ubuntu e disponibilizar artefatos. | Eric criou o workflow pelo GitHub. O print confirmou sucesso da execução #1 em 2 min 21 s, commit `5ff0164`. |
| Envio de `evidencias-linux.zip` | Inspeção dos 10 arquivos, conferência das 81 combinações, cobertura, profiling e análise estática; atualização dos relatórios Markdown. | Foram preservadas separadamente as evidências do Linux e do Windows. A revisão pelos integrantes permanece necessária. |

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
- A compilação e os 77 testes foram repetidos com sucesso na pasta definitiva do repositório. A inspeção local confirmou dois commits existentes e arquivos ainda não versionados; posteriormente, os prints confirmaram commits de ambos no repositório remoto; a conformidade integral com a rubrica ainda precisa ser conferida.
- A mudança para a opção 1 foi comunicada, mas a participação de ambos na explicação do vídeo e os commits relevantes de cada integrante ainda não foram comprovados. Não se deve atribuir a um integrante código produzido pelo outro.
- A execução final em Linux foi confirmada pelo GitHub Actions e pelos artefatos de 02/12/2026: 81 combinações, cobertura 98.48%, profiling com chamadas coerentes e cppcheck sem diagnósticos. O log detalhado dos testes não integra o ZIP. A verificação completa do histórico Git, a revisão linha a linha e o domínio dos algoritmos pelos dois integrantes continuam pendentes de confirmação. Os dados medidos em ambiente de apoio não devem ser apresentados como se fossem medições realizadas nos computadores da dupla.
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
