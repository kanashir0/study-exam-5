# 02 · life — Level 2 · dificuldade 2/5

> **Frase-âncora:** *"Caneta (x, y, draw) → move e só então desenha → vizinhos 3×3 sem o centro → regra 2/3 e 3"*

---

## 1. A proposta

`./life width height iterations`

Um tabuleiro `width × height` começa vazio. Uma "caneta" começa no canto superior
esquerdo e você lê comandos do **stdin** para desenhar o estado inicial:

| Comando | Efeito |
|---|---|
| `w` | move a caneta para cima |
| `a` | move para a esquerda |
| `s` | move para baixo |
| `d` | move para a direita |
| `x` | levanta / abaixa a caneta (liga e desliga o desenho) |
| qualquer outro | nada |

A caneta **não sai do tabuleiro**: se um comando pediria sair, ela simplesmente
fica parada (mas continua desenhando, se estiver abaixada).

Quando o stdin acaba (EOF), você roda `iterations` gerações do Jogo da Vida e
imprime o resultado: `'0'` para célula viva, `' '` (espaço) para morta.
Células fora do tabuleiro contam como mortas.

**Funções permitidas:** `atoi`, `read`, `putchar`, `malloc`, `calloc`, `realloc`, `free`.
Repare: **não tem `printf`, não tem `write` de string** — a impressão é
`putchar` caractere a caractere.

### As regras do Jogo da Vida

| Estado atual | Vizinhos vivos | Próximo estado |
|---|---|---|
| viva | 2 ou 3 | viva |
| viva | qualquer outro | morta |
| morta | exatamente 3 | viva |
| morta | qualquer outro | morta |

## 2. O que está sendo testado

| Competência | Onde aparece |
|---|---|
| Alocação de matriz 2D e liberação sem vazamento | `create_board` / `free_board` |
| Leitura byte a byte de stdin até EOF | `read(0, &c, 1) > 0` |
| Máquina de estados simples | a caneta: posição + flag de desenho |
| Clamp de coordenadas (evitar out-of-bounds) | `y > 0`, `y < h - 1`, etc. |
| Double buffering | o autômato precisa ler o tabuleiro **antigo** enquanto escreve o novo |
| Contagem de vizinhos com checagem de borda | `count_neighbors` |
| Validação de argumentos | `ac != 4`, dimensões ≤ 0 |

O ponto conceitual mais importante: **por que precisa de dois tabuleiros.**
Se você atualizasse no mesmo array, a célula (0,0) já atualizada influenciaria o
cálculo da célula (0,1) — e o subject diz explicitamente *"births and deaths occur
simultaneously"*. Um tabuleiro novo por geração é obrigatório.

## 3. O núcleo → e o que ele puxa

```
        ┌──────────────────────────────────────────────┐
        │  NÚCLEO: o main em 3 fases                   │
        │                                              │
        │   board = create_board(w, h)                 │
        │   read_input(board, w, h)         ← fase 1   │
        │   N × board = update_board(...)   ← fase 2   │
        │   print_board(board, w, h)        ← fase 3   │
        │   free_board(board, h)                       │
        └───────────┬──────────────────────────────────┘
                    │
      ┌─────────────┼──────────────────┬──────────────────┐
      ▼             ▼                  ▼                  ▼
  create_board  read_input        update_board       print_board
  calloc h      x, y, draw = 0    cria NOVO board    '0' se vivo
  calloc cada   while(read 1)     p/ cada célula:      ' ' se morto
    linha       x → toggle          n = vizinhos       '\n' por linha
                wasd → move         aplica regra
                if(draw) marca      libera o VELHO
                                         │
                                         ▼
                                  count_neighbors
                                  duplo for -1..1
                                  pula (0,0)
                                  checa bordas
```

Se você lembrar **só do main de 3 fases**, você sabe exatamente quais 5 funções
precisa escrever e o que cada uma faz. É o exercício com o mapa mental mais limpo
da prova.

### As 2 sacadas que você precisa lembrar

**Sacada 1 — "move e só então desenha".**
A marcação acontece *depois* do movimento, e acontece a **cada comando lido**,
não só nos comandos de movimento:

```c
if (c == 'x') draw = !draw;
else if (c == 'w' && y > 0) y--;
...
if (draw) b[y][x] = 1;      // ← fora do if/else, roda sempre
```

Consequência que os exemplos do subject provam: quando você digita `x` para
**abaixar** a caneta, a célula onde ela já está é marcada imediatamente. E se um
movimento for bloqueado pela borda, a célula atual é marcada de novo (inofensivo).

**Sacada 2 — o clamp está na própria condição do `else if`.**
Não existe um "if de borda" separado. A condição `&& y > 0` faz o comando ser
ignorado quando sairia do tabuleiro. Uma linha, zero if aninhado.

## 4. Roteiro de digitação

```
life.h
  1. #ifndef / includes: stdio.h, stdlib.h, unistd.h
  2. protótipos: create_board, free_board, print_board,
                 read_input, update_board, count_neighbors

life.c   (na ordem: utils → board → main)
  3. create_board     — calloc de h ponteiros + calloc de w ints em cada
  4. free_board       — free de cada linha, depois do vetor
  5. print_board      — duplo for, putchar('0' | ' '), putchar('\n')
  6. read_input       — x, y, draw + while(read) + if(draw) marca
  7. update_board     — cria novo, duplo for, regra, libera velho, retorna novo
  8. count_neighbors  — duplo for -1..1, pula centro, checa bordas
  9. main             — valida ac==4, atoi ×3, valida > 0, 3 fases, free
```

Digite **sempre nessa ordem**. `count_neighbors` por último porque é a única que
você pode escrever "de cabeça fria" depois que o resto já está no lugar.

## 5. O código de referência (comentado)

```c
#include "life.h"

// ---------------- utils ----------------

int **create_board(int w, int h) {
	int **b = calloc(h, sizeof(int *));   // calloc, não malloc: já zera = tudo morto
	for (int i = 0; i < h; i++)
		b[i] = calloc(w, sizeof(int));
	return (b);
}

void free_board(int **b, int h) {
	for (int i = 0; i < h; i++) {
		if (b[i])
			free(b[i]);
	}
	if (b)
		free(b);
}

void print_board(int **b, int w, int h) {
	for (int i = 0; i < h; i++) {
		for (int j = 0; j < w; j++) {
			if (b[i][j])
				putchar('0');       // ZERO, não 'O' maiúsculo
			else
				putchar(' ');
		}
		putchar('\n');              // toda linha termina com \n, inclusive a última
	}
}

// ---------------- board ----------------

void read_input(int **b, int w, int h) {
	int  x = 0;      // coluna
	int  y = 0;      // linha
	int  draw = 0;   // caneta levantada
	char c;

	while (read(0, &c, 1) > 0) {
		if (c == 'x')
			draw = !draw;
		else if (c == 'w' && y > 0)      y--;   // o clamp mora na condição
		else if (c == 'a' && x > 0)      x--;
		else if (c == 's' && y < h - 1)  y++;
		else if (c == 'd' && x < w - 1)  x++;
		if (draw)
			b[y][x] = 1;   // marca DEPOIS de mover, e a cada comando lido
	}
}

int **update_board(int **b, int w, int h) {
	int **new = create_board(w, h);       // tabuleiro NOVO: atualização simultânea

	for (int y = 0; y < h; y++) {
		for (int x = 0; x < w; x++) {
			int n = count_neighbors(b, w, h, x, y);
			if (b[y][x] && (n == 2 || n == 3))
				new[y][x] = 1;            // viva com 2 ou 3 → sobrevive
			else if (!b[y][x] && n == 3)
				new[y][x] = 1;            // morta com exatamente 3 → nasce
			else
				new[y][x] = 0;            // todo o resto morre / continua morta
		}
	}
	free_board(b, h);                     // libera o antigo: sem vazamento
	return (new);
}

int count_neighbors(int **b, int w, int h, int x, int y) {
	int count = 0;

	for (int i = -1; i <= 1; i++) {
		for (int j = -1; j <= 1; j++) {
			// (i || j) pula o centro (i==0 && j==0), o resto é checagem de borda
			if ((i || j) && y + i >= 0 && y + i < h && x + j >= 0 && x + j < w)
				if (b[y + i][x + j])
					count++;
		}
	}
	return (count);
}

// ---------------- main ----------------

int main(int ac, char **av) {
	if (ac != 4)
		return 1;

	int width      = atoi(av[1]);
	int height     = atoi(av[2]);
	int iterations = atoi(av[3]);
	if (width <= 0 || height <= 0 || iterations < 0)
		return 1;

	int **board = create_board(width, height);
	read_input(board, width, height);
	for (int i = 0; i < iterations; i++)
		board = update_board(board, width, height);
	print_board(board, width, height);
	free_board(board, height);
	return 0;
}
```

### O truque do `(i || j)`

```c
for (int i = -1; i <= 1; i++)
    for (int j = -1; j <= 1; j++)
```
Esse duplo for visita as 9 células do quadrado 3×3 centrado em `(y, x)` — incluindo
a própria célula, quando `i == 0 && j == 0`. `(i || j)` é verdadeiro sempre que
**pelo menos um** dos dois é diferente de zero, ou seja, em todas as 8 vizinhas e
em nenhuma outra. É a forma mais curta de dizer "pula o centro".

## 6. Armadilhas

| # | Armadilha | Sintoma | Correção |
|---|---|---|---|
| 1 | Marcar antes de mover | Desenho deslocado 1 célula | `if (draw)` vem **depois** da cadeia de `else if` |
| 2 | Colocar o `if (draw)` dentro do `else if` do movimento | O `x` não pinta a célula inicial | Deixar fora, no fim do `while` |
| 3 | Atualizar no mesmo tabuleiro | Gerações erradas a partir da 1ª | `update_board` cria um `new` |
| 4 | Esquecer `free_board(b, h)` dentro do `update_board` | Vaza um tabuleiro por iteração | Liberar o antigo antes do `return new` |
| 5 | Trocar `x`/`y` nos índices | Segfault em tabuleiro não-quadrado | Convenção fixa: `b[y][x]`, `y` = linha, `x` = coluna |
| 6 | Contar o próprio centro como vizinho | Padrões nunca morrem | `(i \|\| j)` |
| 7 | Imprimir `'O'` em vez de `'0'` | Saída visualmente parecida, diff falha | É o **algarismo zero** |
| 8 | Usar `printf` | Função não permitida | Só `putchar` |
| 9 | Não validar `ac != 4` | Segfault com argumentos faltando | `return 1` |
| 10 | `char c;` com `read` retornando 0 | Loop infinito ou lixo | Condição `> 0`, não `!= -1` |

### Sobre as declarações dentro do `for`

`for (int i = 0; ...)` é C99. Com `cc -Wall -Werror -Wextra` (sem `-std=` explícito)
o GCC usa `gnu17` por padrão e aceita. Se você quiser blindagem total contra uma
máquina configurada com `-std=c89`, declare os índices no topo de cada função —
custa 3 linhas e elimina o risco. É a única "modernidade" que o código usa.

## 7. Auto-teste (30 segundos)

O subject te dá 5 casos com saída exata. Rode todos:

```bash
cc -Wall -Werror -Wextra life.c -o life

echo -n 'sdxddssaaww'                 | ./life 5 5 0  | cat -e
echo -n 'sdxssdswdxdddxsaddawxwdxwaa' | ./life 10 6 0 | cat -e
echo -n 'dxss' | ./life 3 3 0 | cat -e
echo -n 'dxss' | ./life 3 3 1 | cat -e
echo -n 'dxss' | ./life 3 3 2 | cat -e
```

Saídas corretas (confirmadas):
```
     $        (5x5, 0 iter)          0   000  $   (10x6, 0 iter)
 000 $                              0     0  $
 0 0 $                              000  0   $
 000 $                               0  000  $
     $
```
```
 0 $   (3x3, 0)      $      (3x3, 1)    0 $   (3x3, 2)
 0 $              000$                  0 $
 0 $                 $                  0 $
```

O caso `dxss` é o melhor teste de todos: é um **blinker**, o oscilador de período 2
do Jogo da Vida. Vertical → horizontal → vertical. Se as 3 iterações baterem, sua
regra e sua contagem de vizinhos estão certas.

Teste de vazamento:
```bash
echo -n 'dxss' | valgrind -q --leak-check=full ./life 3 3 5
```
Silêncio = sem vazamento.
