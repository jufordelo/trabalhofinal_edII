# Tuple Space Search (main.c) em C

Implementação simples do algoritmo **Tuple Space Search** para classificação de pacotes (regras de firewall), baseada no artigo:

> Srinivasan, V.; Suri, S.; Varghese, G. *Packet Classification using Tuple Space Search*. SIGCOMM, 1999.

## Integrantes

| Nome | Matrícula |
|---|---|
| [JOÃO FRANCISCO ARCARI] | [20250019680] |
| [JÚLIA FORMAGINI GIRARDELO] | [20250015386] |
| [LUCAS VITORIO DORNELES ALBUQUERQUE] | [20260022301] |

Disciplina: [ESTRUTURA DE DADOS II] | Data: [04/10/2026]

## O que o programa faz

Dado um pacote com 5 campos (origem, destino, protocolo, porta de origem e porta de destino) e uma base de filtros, o programa retorna a **posição do filtro de maior prioridade** que corresponde ao pacote, ou `-1` se nenhum corresponder.

Ideia central do main.c:

1. Os filtros são agrupados pelo seu "formato", chamado de **tupla**.
2. Cada tupla tem sua própria **tabela hash**.
3. Na busca, para cada tupla é feita **uma consulta hash**, em vez de comparar o pacote com todos os filtros.

Como o número de tuplas costuma ser bem menor que o número de filtros, a busca tende a ser mais barata que a busca linear.

### Representação usada

- Cada filtro é um vetor de 5 inteiros: `{origem, destino, protocolo, porta_origem, porta_destino}`.
- O valor `-1` significa "qualquer valor" (curinga).
- A **tupla** é uma máscara de 5 bits. O bit é 1 se o campo é especificado e 0 se é curinga.
  - Exemplo: `{1, 2, 6, -1, 80}` tem máscara `10111`.
- Prioridade: quanto menor a posição do filtro na lista, maior a prioridade.

## Estrutura dos arquivos

| Arquivo | Descrição |
|---|---|
| `main.c.c` | Código-fonte (função `buscar_filtro`) |
| `testes.c` | Programa de testes: contém o `main` e chama `buscar_filtro` |
| `README.md` | Este arquivo, com instruções de compilação, execução e testes |

Não há Makefile. O projeto tem dois arquivos-fonte e compila com um comando do `gcc`, descrito abaixo. O `testes.c` não funciona sozinho, pois depende do `main.c.c`.

## Dependências

- Compilador C com suporte a (`gcc`)
- Biblioteca padrão do C (`stdio.h`). Nenhuma biblioteca externa é necessária.

Em Debian/Ubuntu:

```bash
sudo apt install build-essential
```

## Compilação

Na pasta que contém o `main.c.c` e o `testes.c`, execute:

```bash
gcc -std=c99 -Wall -Wextra -o main.c main.c.c testes.c
```

Isso gera o executável `main.c` (no Windows com MinGW, `main.c.exe`). Não deve aparecer nenhum aviso.

Significado das opções:

| Opção | Função |
|---|---|
| `-std=c99` | Usa o padrão C99 |
| `-Wall -Wextra` | Mostra avisos do compilador |
| `-o main.c` | Define o nome do executável |
| `main.c.c testes.c` | Arquivos compilados e ligados em um único programa |

## Execução

Linux e macOS:

```bash
./main.c
```

Windows (Prompt de Comando ou PowerShell):

```bash
main.c.exe
```

## Testes

Os testes estão no `testes.c` e rodam automaticamente ao executar o programa. São 4 casos, usando 3 filtros:

| # | Teste | Resultado esperado |
|---|---|---|
| 1 | Pacote TCP na porta 80 | filtro `0` |
| 2 | Pacote UDP na porta 53 | filtro `1` |
| 3 | Pacote TCP em outra porta | filtro `2` (filtro mais geral) |
| 4 | Pacote sem correspondência | `-1` |

Os filtros usados:

```c
int filtros[3][5] = {
    {1, 2, 6, -1, 80},    // filtro 0
    {1, 2, 17, -1, 53},   // filtro 1
    {-1, -1, 6, -1, -1}   // filtro 2
};
```

Saída esperada:

```
Testes simples do main.c

[OK] Pacote TCP na porta 80
[OK] Pacote UDP na porta 53
[OK] Pacote TCP em outra porta
[OK] Pacote sem filtro correspondente

Resultado: 4 de 4 testes passaram.
```

Observação: no teste 1, o pacote casa com os filtros `0` e `2`. O programa retorna `0` porque o filtro de menor posição tem maior prioridade.

## Estruturas de dados

| Estrutura | Para que serve |
|---|---|
| `Tupla` | Uma máscara de 5 bits e uma tabela hash (vetor `cabeca` com `TAM_HASH` posições) |
| `tuplas[]` | Vetor com todas as tuplas encontradas (o espaço de tuplas) |
| `proximo[]` | Vetor que encadeia os filtros que caem no mesmo bucket |

Cada posição `cabeca[b]` guarda a posição do primeiro filtro do bucket `b` (ou `-1` se estiver vazio). O vetor `proximo[i]` indica o próximo filtro do mesmo bucket depois do filtro `i`. As colisões da tabela hash são tratadas por essa lista encadeada feita com índices de vetor, sem alocação dinâmica.

## Funções principais

| Função | O que faz |
|---|---|
| `calcular_mascara` | Gera a máscara (tupla) de um filtro |
| `calcular_hash` | Calcula o bucket usando apenas os campos especificados pela máscara |
| `achar_ou_criar_tupla` | Procura a tupla de uma máscara e cria se ainda não existir |
| `construir_main.c` | Coloca cada filtro na tabela hash da sua tupla |
| `casa` | Confere se o pacote corresponde ao filtro (trata colisões de hash) |
| `buscar_filtro` | Busca o filtro de maior prioridade para um pacote |

## Limitações conhecidas

- **Sem prefixos de IP.** O artigo usa o comprimento do prefixo de cada campo. Aqui cada campo é valor exato ou curinga (`-1`), então a tupla é uma máscara de 5 bits.
- **Sem faixas de porta.** Não há tratamento de ranges (nível de aninhamento e `RangeId` do artigo). Portas são valor exato ou curinga.
- **Não implementa as otimizações do artigo:** Tuple Pruning, marcadores e pré-computação, Rectangle Search e a heurística de balanceamento.
- **Sem inserção e remoção dinâmica de um filtro.** A base é montada de uma vez por `construir_main.c`, que reconstrói tudo. Se os filtros mudarem, é preciso chamá-la novamente.
- **Limites fixos no código:** no máximo 100 filtros (`MAX_FILTROS`), 32 tuplas (`MAX_TUPLAS`, o máximo possível com 5 campos) e 16 buckets por tabela hash (`TAM_HASH`). O código não verifica se a quantidade de filtros ultrapassa 100, então uma base maior causaria erro de memória.
- **Estado global.** A estrutura do main.c fica em variáveis globais (`tuplas`, `num_tuplas`, `proximo`, `base`), então só existe uma base ativa por vez. Isso foi mantido para que `buscar_filtro` tenha a assinatura pedida pelos testes.
- **Os testes não medem desempenho.** Eles verificam apenas a correção em 4 casos simples. Não há benchmark comparando o main.c com a busca linear, e o programa não comprova os ganhos de desempenho descritos no artigo.
- **Valores negativos.** Como `-1` é o curinga, ele não pode ser usado como valor real de um campo.