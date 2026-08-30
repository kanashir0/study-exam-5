# 05 · bsq — Level 2 · dificuldade 4/5

> **Frase-âncora:** *"Lê e valida → dp = min3 + 1 → pinta de trás pra frente"*

---

## 1. A proposta

**B**iggest **S**quare: achar o maior quadrado que cabe num mapa sem cobrir
obstáculos, e pintá-lo.

O mapa vem num arquivo passado como argumento. A **primeira linha** é o cabeçalho,
com 4 campos separados por espaço:

```
9 . o x
│ │ │ └── caractere "cheio"      (com o que pintar)
│ │ └──── caractere "obstáculo"
│ └────── caractere "vazio"
└──────── número de linhas do mapa
```

Depois vêm as linhas do mapa. Você substitui os caracteres "vazio" por "cheio"
formando o maior quadrado possível. Havendo empate, escolhe-se o **mais em cima**,
e depois o **mais à esquerda**.

Sem argumentos → lê do **stdin**. Com vários argumentos → processa cada mapa, e
cada solução (ou `map error`) é seguida de uma quebra de linha.

**Funções permitidas:** `malloc`, `calloc`, `realloc`, `free`, `fopen`, `fclose`,
`getline`, `fscanf`, `fputs`, `fprintf`, `stderr`, `stdout`, `stdin`, `errno`.
Repare: tem `getline` e `fscanf` — **não precisa escrever parser de linha na mão**,
e não tem `open`/`read`/`write`.

### As regras de mapa válido (as 7 que reprovam)

| # | Regra | Arquivo de teste no repo |
|---|---|---|
| 1 | Todas as linhas têm o mesmo comprimento | `invalid1.txt` |
| 2 | Só aparecem os caracteres declarados no cabeçalho | `invalid2.txt` |
| 3 | Os 3 caracteres têm que ser **diferentes entre si** | `invalid3.txt` (`.` e `.`) |
| 4 | Os caracteres têm que ser imprimíveis | `invalid4.txt` (byte `0x01`) |
| 5 | O número de linhas tem que bater com o cabeçalho | `invalid5.txt` (diz 3, tem 4) |
| 6 | O número de linhas tem que ser > 0 | `invalid6.txt` (`-4`) |
| 7 | O cabeçalho tem que ter os 4 campos | — |

Em caso de mapa inválido: imprimir `map error` **na saída de erro** (`stderr`),
seguido de quebra de linha, e seguir para o próximo mapa.

## 2. O que está sendo testado

| Competência | Onde aparece |
|---|---|
| Programação dinâmica | `dp[r][c] = min3(...) + 1` |
| Parsing defensivo | as 7 regras acima, cada uma um `return NULL` |
| `fscanf` com formato | `"%d %c %c %c\n"` e conferir o retorno `!= 4` |
| `getline` (alocação automática) | leitura de linhas de comprimento arbitrário |
| Diferença stdout vs stderr | mapa vai pro `stdout`, erro vai pro `stderr` |
| Gerenciar arquivo **ou** stdin no mesmo código | `FILE *fp = file ? fopen(...) : stdin` |
| Matriz 2D + liberação | `grid` e `dp` |
| Processar N argumentos com estado limpo | reusar o `t_map` entre mapas |

O ponto conceitual central: **a recorrência da PD.**

> `dp[r][c]` = lado do maior quadrado cujo **canto inferior direito** é `(r, c)`.

Se `(r, c)` é obstáculo, `dp[r][c] = 0`. Se é vazio:

```
dp[r][c] = min( dp[r-1][c] , dp[r][c-1] , dp[r-1][c-1] ) + 1
              ↑ acima        ↑ esquerda   ↑ diagonal
```

**Por que os três, e por que o mínimo:** para existir um quadrado de lado `k`
terminando em `(r, c)`, precisam existir simultaneamente quadrados de lado ≥ `k-1`
terminando em cima, à esquerda e na diagonal. O menor dos três é o gargalo. É o
truque inteiro do exercício — se você lembrar dessa frase, você reconstrói o
algoritmo mesmo sem lembrar o código.

## 3. O núcleo → e o que ele puxa

```
   ┌─────────────────────────────────────────────────────────────┐
   │  NÚCLEO: dp[r][c] = min3(cima, esq, diag) + 1               │
   │  (só se a célula for 'vazio'; primeira linha/coluna = 1)     │
   └──────────────────────────┬──────────────────────────────────┘
                              │ preciso de um grid válido para rodar
                              ▼
   ┌─────────────────────────────────────────────────────────────┐
   │  read_file: cabeçalho → validações → linhas → validações     │
   │  qualquer falha = return NULL = "map error"                  │
   └──────────────────────────┬──────────────────────────────────┘
                              │ e de onde vem o max?
                              ▼
   guardo max, max_row, max_col enquanto preencho o dp
   (comparação com > estrito, varrendo linha por linha,
    garante automaticamente "mais em cima, depois mais à esquerda")
                              │
                              ▼
   ┌─────────────────────────────────────────────────────────────┐
   │  pinta DE TRÁS PRA FRENTE:                                   │
   │  de (max_row - max + 1, max_col - max + 1) até (max_row, max_col) │
   └─────────────────────────────────────────────────────────────┘
```

### O desempate sai de graça

Você não escreve nenhuma lógica de "mais em cima, mais à esquerda". Ela vem
sozinha de dois detalhes:

1. o duplo `for` varre **linha por linha, da esquerda para a direita**;
2. a atualização usa `>` **estrito**, não `>=`.

Assim, entre vários quadrados de tamanho máximo igual, o **primeiro encontrado**
vence — e o primeiro na varredura linha-a-linha é justamente o mais em cima e,
em empate de linha, o mais à esquerda. Como todos os quadrados empatados têm o
mesmo lado, ordenar pelos cantos inferiores direitos dá a mesma ordem que ordenar
pelos cantos superiores esquerdos.

### Por que pintar "de trás pra frente"

O `dp` te dá o canto **inferior direito** (`max_row`, `max_col`) e o **lado**
(`max`). O canto superior esquerdo é, portanto, `max_row - max + 1` e
`max_col - max + 1`. Daí o loop:

```c
for (int r = max_row - max + 1; r <= max_row; r++)
    for (int c = max_col - max + 1; c <= max_col; c++)
        map->grid[r][c] = map->full;
```

> Mnemônico: **"o dp aponta pro canto de baixo à direita; volte `max - 1` casas
> para achar o de cima à esquerda"**.

## 4. Roteiro de digitação

```
bsq.h
  1. includes: fcntl.h, stdio.h, stdlib.h, unistd.h
  2. typedef struct s_map { rows, cols, empty, full, obstacle, char **grid } t_map;
  3. protótipos das 8 funções

bsq.c   (utils → input → solve → main)
  4. print_map        — fprintf(stdout, "%s\n", grid[i])
  5. free_map         — libera cada linha + o vetor, zera o ponteiro
  6. ft_strlen        — para no '\0' OU no '\n'   ← detalhe crítico
  7. is_printable     — c >= 32 && c <= 126
  8. read_file        — a função grande: cabeçalho, validações, linhas, sobra
  9. process_input    — read_file ? (solve + print) : "map error"; free no fim
 10. min3             — o menor de três
 11. solve_bsq        — aloca dp, preenche, acha max, pinta, libera dp
 12. main             — sem args → stdin; com args → loop com '\n' separador
```

Escreva `read_file` **por último** entre as funções de verdade, mesmo que ela
apareça antes no arquivo — é a mais longa e a que mais exige concentração.

## 5. O código de referência (comentado)

### `bsq.h`
```c
#ifndef BSQ_H
#define BSQ_H

#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct s_map {
	int		rows;
	int		cols;
	char	empty;
	char	full;
	char	obstacle;
	char	**grid;
}	t_map;

int		is_printable(char c);
void	print_map(t_map *map);
void	free_map(t_map *map);
size_t	ft_strlen(char *s);

t_map	*read_file(t_map *map, char *file);
void	process_input(t_map *map, char *file);

int		min3(int a, int b, int c);
void	solve_bsq(t_map *map);

#endif
```

### utils
```c
void print_map(t_map *map) {
	if (!map || !map->grid)
		return ;
	for (int i = 0; i < map->rows; i++)
		fprintf(stdout, "%s\n", map->grid[i]);   // stdout: a solução
}

void free_map(t_map *map) {
	for (int i = 0; i < map->rows; i++) {
		if (map->grid && map->grid[i])
			free(map->grid[i]);                  // getline alocou cada linha
	}
	if (map->grid) {
		free(map->grid);
		map->grid = NULL;   // zerar é essencial: o t_map é REUSADO no próximo mapa
	}
}

// strlen que também para no '\n' — é assim que o '\n' do getline é ignorado
size_t ft_strlen(char *s) {
	size_t len = 0;
	while (s[len] != '\0' && s[len] != '\n')
		len++;
	return (len);
}

int is_printable(char c) { return (c >= 32 && c <= 126); }
```

### `read_file` — a função que decide tudo
```c
t_map *read_file(t_map *map, char *file) {
	// arquivo OU stdin, decidido por um ternário
	FILE *fp = file ? fopen(file, "r") : stdin;
	if (!fp)
		return (NULL);                           // arquivo inexistente = map error

	// --- cabeçalho: os 4 campos ---
	if (fscanf(fp, "%d %c %c %c\n", &map->rows, &map->empty,
	           &map->obstacle, &map->full) != 4) {   // != 4 pega cabeçalho incompleto
		if (file) fclose(fp);
		return (NULL);
	}

	// --- validações do cabeçalho: linhas > 0, 3 chars distintos e imprimíveis ---
	if (map->rows <= 0
		|| map->empty == map->obstacle || map->empty == map->full
		|| map->obstacle == map->full
		|| !is_printable(map->empty) || !is_printable(map->obstacle)
		|| !is_printable(map->full)) {
		if (file) fclose(fp);
		return (NULL);
	}

	// --- as linhas do mapa ---
	map->cols = 0;
	map->grid = calloc(map->rows, sizeof(char *));
	for (int i = 0; i < map->rows; i++) {
		char   *line = NULL;
		size_t  len = 0;
		if (getline(&line, &len, fp) == -1) {   // acabou o arquivo cedo demais
			if (file) fclose(fp);
			return (NULL);
		}

		int line_len = ft_strlen(line);
		if (line[line_len] == '\n')
			line[line_len] = '\0';              // corta o '\n' → vira string limpa

		if (i == 0)
			map->cols = line_len;               // a 1ª linha define a largura
		else if (line_len != map->cols) {       // as outras têm que bater
			free(line);
			if (file) fclose(fp);
			return (NULL);
		}

		// só os caracteres declarados podem aparecer
		for (int j = 0; j < map->cols; j++) {
			if (line[j] != map->empty && line[j] != map->obstacle) {
				free(line);
				if (file) fclose(fp);
				return (NULL);
			}
		}
		map->grid[i] = line;                    // guarda o ponteiro do getline
	}

	// --- sobrou linha depois do número declarado? mapa inválido ---
	char   *extra = NULL;
	size_t  len = 0;
	if (getline(&extra, &len, fp) != -1) {
		free(extra);
		if (file) fclose(fp);
		return (NULL);
	}
	free(extra);                                // getline aloca mesmo falhando
	if (file) fclose(fp);
	return (map);
}
```

> **Detalhe do `fclose`:** só fecha se `file` não for NULL. Se a entrada é `stdin`,
> fechar seria errado — e é por isso que o `if (file)` aparece antes de **todo**
> `fclose`. É repetitivo de propósito.

### `process_input` e o solver
```c
void process_input(t_map *map, char *file) {
	if (read_file(map, file) != NULL) {
		solve_bsq(map);
		print_map(map);
	}
	else
		fprintf(stderr, "map error\n");   // stderr, não stdout
	free_map(map);                        // libera em qualquer um dos dois caminhos
}

int min3(int a, int b, int c) {
	if (a <= b && a <= c) return a;
	if (b <= a && b <= c) return b;
	return c;
}

void solve_bsq(t_map *map) {
	// tabela auxiliar do mesmo tamanho do mapa
	int **dp = calloc(map->rows, sizeof(int *));
	for (int i = 0; i < map->rows; i++)
		dp[i] = calloc(map->cols, sizeof(int));

	int max = 0, max_row = 0, max_col = 0;

	for (int r = 0; r < map->rows; r++) {
		for (int c = 0; c < map->cols; c++) {
			if (map->grid[r][c] == map->empty) {
				if (r == 0 || c == 0)
					dp[r][c] = 1;         // borda: no máximo 1×1
				else
					dp[r][c] = min3(dp[r - 1][c], dp[r][c - 1], dp[r - 1][c - 1]) + 1;
				if (dp[r][c] > max) {     // '>' ESTRITO: dá o desempate de graça
					max = dp[r][c];
					max_row = r;
					max_col = c;
				}
			}
			// obstáculo: dp fica 0 (o calloc já zerou)
		}
	}

	// pinta do canto superior esquerdo até o inferior direito
	// se max == 0 (nenhuma célula vazia), o loop simplesmente não roda
	for (int r = max_row - max + 1; r <= max_row; r++) {
		for (int c = max_col - max + 1; c <= max_col; c++)
			map->grid[r][c] = map->full;
	}

	for (int i = 0; i < map->rows; i++)
		free(dp[i]);
	free(dp);
}
```

### `main`
```c
int main(int ac, char **av) {
	t_map *map = calloc(1, sizeof(t_map));   // calloc: grid começa NULL, rows 0

	if (ac < 2)
		process_input(map, NULL);            // sem argumento → stdin
	else {
		for (int i = 1; i < ac; i++) {
			if (i > 1)
				fprintf(stdout, "\n");       // separador entre mapas
			process_input(map, av[i]);
		}
	}
	free(map);
	return (0);
}
```

## 6. Armadilhas

| # | Armadilha | Sintoma | Correção |
|---|---|---|---|
| 1 | `map error` no `stdout` | Sai misturado com o mapa | `fprintf(stderr, ...)` |
| 2 | Esquecer `\n` depois de `map error` | Diff falha | `"map error\n"` |
| 3 | Não checar o retorno do `fscanf` | Lixo em `rows`, segfault | `!= 4` |
| 4 | `fclose(stdin)` | Comportamento indefinido no próximo mapa | `if (file) fclose(fp);` sempre |
| 5 | Não cortar o `\n` da linha do `getline` | Larguras não batem, tudo vira map error | `ft_strlen` que para no `\n` + `line[len] = '\0'` |
| 6 | Não liberar o `line` nos caminhos de erro | Vazamento | `free(line)` antes de cada `return NULL` |
| 7 | Não liberar o `extra` do `getline` final | Vazamento | `getline` aloca **mesmo retornando -1** |
| 8 | Não zerar `map->grid` no `free_map` | Double free no 2º mapa | `map->grid = NULL;` |
| 9 | Usar `>=` no lugar de `>` ao guardar o max | Escolhe o quadrado errado no empate | `>` estrito |
| 10 | Não tratar `max == 0` | Loop de pintura com índices negativos | Já resolvido: `for (r = 1; r <= 0)` não executa |
| 11 | Esquecer o `\n` separador entre múltiplos mapas | Diff falha com 2+ argumentos | `if (i > 1) fprintf(stdout, "\n");` |
| 12 | Aceitar mapa com linhas a mais | `invalid5.txt` passa | O `getline` extra no fim do `read_file` |
| 13 | Validar `is_printable` só em alguns chars | `invalid4.txt` passa | Nos três |

### Um ponto de atenção real sobre a saída com múltiplos mapas

O subject diz: *"each solution or 'map error' must be followed by a line break"*
— ou seja, quebra **depois** de cada mapa. A implementação do repositório imprime
a quebra **antes** de cada mapa a partir do segundo, o que produz separação entre
mapas, mas **não** uma quebra após o último.

Na prática os dois formatos costumam ser aceitos, e a versão do repositório é a
mais comum na comunidade. Se você quiser seguir o subject ao pé da letra, a
alteração é trocar o separador por uma quebra depois de cada `process_input`:

```c
for (int i = 1; i < ac; i++) {
    process_input(map, av[i]);
    fprintf(stdout, "\n");     // quebra DEPOIS de cada mapa, inclusive o último
}
```
Escolha um dos dois e decore só ele — não fique alternando na hora da prova.

### Sobre a ordem aparentemente "errada" quando você usa pipe

```bash
./bsq valid1.txt invalid1.txt | cat
```
Pode mostrar `map error` antes do mapa. Isso **não é bug**: `stderr` é sem buffer
e `stdout` vira buffer de bloco quando redirecionado. No terminal, sem pipe, a
ordem sai correta. O avaliador compara os dois fluxos separadamente.

## 7. Auto-teste (30 segundos)

```bash
cc -Wall -Werror -Wextra bsq.c -o bsq
```

**Teste 1 — o exemplo do subject** (é o teste mais valioso, tem gabarito exato):
```bash
printf '9 . o x\n...........................\n....o......................\n............o..............\n...........................\n....o......................\n...............o...........\n...........................\n......o..............o.....\n..o.......o................\n' > ex.txt
./bsq ex.txt
```
Saída correta (confirmada, caractere a caractere):
```
.....xxxxxxx...............
....oxxxxxxx...............
.....xxxxxxxo..............
.....xxxxxxx...............
....oxxxxxxx...............
.....xxxxxxx...o...........
.....xxxxxxx...............
......o..............o.....
..o.......o................
```

**Teste 2 — os 6 mapas inválidos do repositório** (cobrem 6 das 7 regras):
```bash
for i in 1 2 3 4 5 6; do printf "invalid$i: "; ./bsq maps/invalid$i.txt 2>&1 >/dev/null; done
```
Tem que sair `map error` nas 6 linhas.

**Teste 3 — stdin e múltiplos argumentos:**
```bash
./bsq < maps/valid1.txt              # tem que funcionar sem argumento
./bsq maps/valid1.txt maps/valid1.txt | cat -e   # separação entre os dois mapas
```

**Teste 4 — vazamentos:**
```bash
valgrind -q --leak-check=full ./bsq ex.txt maps/invalid2.txt
```
Silêncio = limpo (confirmado). O caminho de erro é o que mais vaza — por isso o
teste mistura um mapa válido com um inválido.

### O que treinar se o tempo for curto

Se você só tiver tempo para praticar **uma** parte do bsq, treine o `read_file`.
O `solve_bsq` são 30 linhas com uma fórmula única que, uma vez entendida, não se
esquece. O `read_file` são 7 validações independentes, e esquecer **uma** já
significa reprovar num dos mapas de teste.
