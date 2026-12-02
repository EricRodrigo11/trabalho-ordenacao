# Análise estática — cppcheck

**Data:** 01/12/2026 · **Ambiente:** Windows 11 / MSYS2 UCRT64 · **Versão:** ordenacao3

## 1. Execução

O primeiro `make cppcheck` falhou com código 127 porque a ferramenta não estava acessível. Após a orientação de instalação pelo MSYS2, o comando foi executado novamente e analisou 9 de 9 arquivos. A versão exata do cppcheck não foi registrada nos arquivos enviados.

```bash
make cppcheck
```

Comando do Makefile:

```bash
cppcheck --enable=all --std=c11 --suppress=missingIncludeSystem --suppress=checkersReport src tests > docs/cppcheck_bruto.txt 2>&1
```

## 2. Resultado

| Severidade | Quantidade |
| --- | ---: |
| error | 0 |
| warning | 0 |
| style | 19 |
| information | 5 |
| Total | 24 |

A contagem foi conferida no [relatório bruto](cppcheck_bruto.txt), sem contar mensagens de progresso. O requisito de ausência de `error` foi atendido na execução registrada.

## 3. Apontamentos, correções e justificativas

| Apontamento | O que foi corrigido | O que foi mantido e por quê |
| --- | --- | --- |
| `staticFunction` (19 ocorrências) | Não há evidência de alteração de código após a análise. | Funções auxiliares ainda têm ligação externa. A recomendação é restringir a visibilidade ao arquivo com `static` se não forem usadas externamente. Trata-se de melhoria de encapsulamento, não de erro de ordenação. |
| `normalCheckLevelMaxBranches` (5 ocorrências) | Nenhuma alteração confirmada. | Foi mantido o nível normal de análise. A ferramenta limitou os caminhos examinados; não há evidência de análise exaustiva. |

### 3.1 Funções indicadas para `static`

| Arquivo | Linha | Função |
| --- | ---: | --- |
| `src/bench.c` | 41 | `gerar_entrada` |
| `src/main.c` | 50 | `imprimir` |
| `src/main.c` | 65 | `cabecalho` |
| `src/main.c` | 71 | `executar` |
| `src/main.c` | 97 | `buscar_algoritmo` |
| `src/main.c` | 106 | `uso` |
| `src/main.c` | 112 | `modo_terminal` |
| `src/main.c` | 159 | `limpar_buffer` |
| `src/main.c` | 167 | `ler_inteiro` |
| `src/main.c` | 181 | `ler_quantidade` |
| `src/main.c` | 193 | `mostrar_resultados` |
| `src/main.c` | 206 | `menu` |
| `tests/test_basic.c` | 40 | `conferir` |
| `tests/test_basic.c` | 51 | `comparar` |
| `tests/test_basic.c` | 66 | `gerar` |
| `tests/test_basic.c` | 83 | `testar` |
| `tests/test_basic.c` | 102 | `testar_algoritmo` |
| `tests/test_basic.c` | 141 | `medir` |
| `tests/test_basic.c` | 153 | `testar_metricas` |

Exemplo de correção sugerida, ainda não aplicada nesta documentação:

```c
static void imprimir(const int v[], int n) {
    /* Corpo original da função. */
}
```

Não tornar `static` as seis funções públicas declaradas em `algoritmos.h`, pois elas precisam ser acessadas de outros arquivos. Caso sejam realizadas mudanças, recompilar e repetir testes e análise estática.

### 3.2 Limitação de caminhos

A informação `normalCheckLevelMaxBranches` aparece em `merge.c`, `quick.c`, `bench.c`, `main.c` e `test_basic.c`. Uma análise complementar pode ser realizada com `--check-level=exhaustive` se a versão instalada oferecer a opção. Essa execução não foi realizada nos registros enviados.

## 4. Conclusão

O relatório não apresenta erros nem warnings, mas contém sugestões de qualidade e limitações de alcance. A ausência de diagnósticos não garante ausência de bugs. O Makefile atual não usa `--error-exitcode`; portanto, a leitura do relatório é essencial, mesmo quando o comando termina normalmente. A opção `--error-exitcode=1` pode ser avaliada para automatizar a detecção de diagnósticos, observando que recomendações de estilo também podem causar retorno não zero. A validação complementar em Linux foi concluída em 02/12/2026.

**Fontes:** [cppcheck_bruto.txt](cppcheck_bruto.txt), Makefile da V3 e [Especificação do trabalho prático](https://lambdageo-edu.github.io/book-estrutura-de-dados/laboratorios/02_trabalho_pratico_ordenacao/), seções 5.1 e 7.2. Redação com apoio de IA, a revisar pela dupla.

## 5. Validação complementar — Linux

O [relatório Linux](linux/cppcheck_bruto.txt) contém 9/9 arquivos analisados, sem diagnósticos de erro, warning, estilo ou informação. As 19 recomendações de estilo e 5 informações do Windows permanecem documentadas. Diferenças entre versões/configurações podem explicar o resultado, mas a causa não foi confirmada. Consulte [validação complementar](validacao-linux.md).
