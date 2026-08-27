# Exam Rank 05 — Visão geral e plano de estudo

## Como a prova funciona

Você recebe **1 exercício sorteado do Level 1** e **1 exercício sorteado do Level 2**.
Sem internet, sem colega, sem man page decente. Só você, o editor e o compilador.

| Nível | Exercícios possíveis | Linguagem | Você escreve |
|---|---|---|---|
| Level 1 | `vect2`, `polyset`, `bigint` | C++98 | 156–212 linhas |
| Level 2 | `life`, `bsq` | C | 105–162 linhas |

São **5 exercícios no total**. Não dá para escolher — tem que saber os 5.

### Flags de compilação (decore isso também)

```
# Level 1 (C++)
c++ -Wall -Werror -Wextra -std=c++98 main.cpp vect2.cpp
c++ -Wall -Werror -Wextra -std=c++98 main.cpp bigint.cpp
c++ -Wall -Werror -Wextra -std=c++98 main.cpp array_bag.cpp tree_bag.cpp \
    searchable_array_bag.cpp searchable_tree_bag.cpp set.cpp

# Level 2 (C)
cc -Wall -Werror -Wextra life.c
cc -Wall -Werror -Wextra bsq.c
```

`-Werror` significa que **qualquer warning reprova**. Variável não usada, comparação
`int` vs `size_t`, parâmetro ignorado — tudo vira erro. Isso mata mais gente do que
a lógica em si.

---

## Ordem de estudo (do mais fácil para o mais difícil)

A ordem abaixo é por **dificuldade de recriar do zero sob pressão**, não por
tamanho do código.

### 1º — `vect2` (Level 1) · dificuldade 1/5

Puro operator overloading. Zero algoritmo, zero alocação de memória, zero ponteiro.
São 21 funções, mas 17 delas seguem 4 padrões que se repetem. É o exercício onde
a memorização mecânica funciona 100%.

**Por que começar por aqui:** ele te ensina a "forma canônica ortodoxa" e o padrão
`operator OP` / `operator OP=` que você vai reusar no `bigint`. Estudar vect2
primeiro adianta metade do bigint.

### 2º — `life` (Level 2) · dificuldade 2/5

Três fases independentes e curtas: ler comandos, iterar o autômato, imprimir.
Nenhuma delas passa de 20 linhas. O subject traz **5 exemplos prontos** com saída
esperada, então você consegue validar sozinho em 30 segundos.

**Por que é o 2º:** é o Level 2 mais fácil dos dois com folga, e você quer ter um
dos dois níveis "no bolso" o quanto antes.

### 3º — `polyset` (Level 1) · dificuldade 2.5/5

6 arquivos, mas o menor volume de código de todo o Level 1 (156 linhas) e
**nenhum algoritmo além de um `for` e um `while`**. É quase todo boilerplate com
padrão rígido: cada classe = forma canônica + 1 método próprio.

**Por que não é o mais difícil, apesar da fama:** o que assusta é a herança múltipla
em diamante, mas os headers com `virtual public bag` **já vêm prontos no diretório**.
Você só precisa não estragá-los. O risco real aqui é erro de compilação em 6 arquivos,
não erro de lógica.

> Se você achar que herança múltipla te trava mais do que aritmética de índices,
> troque este com o `bigint`. Mas a recomendação padrão é esta ordem.

### 4º — `bigint` (Level 1) · dificuldade 3/5

O único Level 1 com um algoritmo de verdade: soma com carry, dígito a dígito.
Mais 12 operadores em volta dele. O erro clássico é errar o índice do carry ou a
ordem dos dígitos (big-endian vs little-endian) e só descobrir na hora do teste.

### 5º — `bsq` (Level 2) · dificuldade 4/5

O mais difícil da prova. Duas partes independentes que ambas precisam estar certas:

- **parsing + validação** (a metade que reprova todo mundo — são ~7 regras de mapa
  inválido, cada uma valendo um "map error");
- **programação dinâmica** `dp[r][c] = min(cima, esquerda, diagonal) + 1`.

Além disso é o único que lida com arquivo, `stdin`, múltiplos argumentos e saída
em `stderr`.

---

## Plano de 5 dias (se tiver 5 dias)

| Dia | Manhã | Tarde | Noite |
|---|---|---|---|
| 1 | vect2: ler + entender | vect2: escrever do zero 2× | life: ler + entender |
| 2 | life: escrever do zero 2× | polyset: ler + entender | polyset: escrever do zero 1× |
| 3 | polyset: escrever do zero 1× | bigint: ler + entender | bigint: escrever do zero 2× |
| 4 | bsq: ler + entender | bsq: escrever do zero 2× | revisão: vect2 + life cronometrados |
| 5 | Simulado: 1 sorteado lvl1 + 1 sorteado lvl2, cronometrado | Refazer o que falhou | Revisão das armadilhas |

**Regra de ouro:** "escrever do zero" significa **arquivo em branco, sem olhar nada**.
Ler a solução 10 vezes não fixa; escrever errado 2 vezes e corrigir, fixa.

---

## O método de memorização usado neste material

Para cada exercício você vai encontrar:

1. **O núcleo** — 1 função (ou 1 invariante) que, uma vez lembrada, permite deduzir
   todo o resto. Se você travar na prova, é isso que você tenta lembrar primeiro.
2. **As derivações** — as funções que saem do núcleo por regra mecânica
   ("compostos = `*this = *this OP other; return *this`").
3. **O roteiro de digitação** — a ordem exata para escrever, de cima para baixo,
   sem voltar. Digitar sempre na mesma ordem cria memória motora.
4. **A frase-âncora** — uma frase curta em português que resume o exercício inteiro.
   Você decora a frase, a frase puxa o código.
5. **As armadilhas** — o que faz o código quebrar mesmo estando "quase certo".
6. **O auto-teste** — como confirmar em 30 segundos que está certo.

### Como usar as frases-âncora

| Exercício | Frase-âncora |
|---|---|
| `vect2` | *"3 aritméticos → 3 compostos → 4 incrementos → 1 unário → 2 comparações → 2 colchetes → 2 livres"* |
| `bigint` | *"É uma string sem zeros à esquerda; soma com carry, e todo o resto delega"* |
| `polyset` | *"Herdo, delego, e só acrescento `has`. O `set` embrulha: `insert` filtra, o resto repassa"* |
| `life` | *"Caneta (x, y, draw) → move e só então desenha → vizinhos 3×3 sem o centro → regra 2/3 e 3"* |
| `bsq` | *"Lê e valida → dp = min3 + 1 → pinta de trás pra frente"* |

Decore as 5 frases **antes** de decorar qualquer linha de código. Na prova, a frase
é o seu ponto de recuperação quando der branco.

---

## Arquivos deste material

- `01-vect2.md`
- `02-life.md`
- `03-polyset.md`
- `04-bigint.md`
- `05-bsq.md`
- `99-armadilhas.md` — folha única de revisão para o dia da prova
