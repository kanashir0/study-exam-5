# 99 · Folha de revisão — leia isto no dia da prova

## As 5 frases-âncora

| Exercício | Frase |
|---|---|
| `vect2` | 3 aritméticos → 3 compostos → 4 incrementos → 1 unário → 2 comparações → 2 colchetes → 2 livres |
| `bigint` | É uma string sem zeros à esquerda; soma com carry, e todo o resto delega |
| `polyset` | Herdo, delego, e só acrescento `has`. O `set` embrulha: `insert` filtra, o resto repassa |
| `life` | Caneta (x, y, draw) → move e só então desenha → vizinhos 3×3 sem o centro → regra 2/3 e 3 |
| `bsq` | Lê e valida → dp = min3 + 1 → pinta de trás pra frente |

## Linhas de compilação

```bash
c++ -Wall -Werror -Wextra -std=c++98 main.cpp vect2.cpp
c++ -Wall -Werror -Wextra -std=c++98 main.cpp bigint.cpp
c++ -Wall -Werror -Wextra -std=c++98 main.cpp array_bag.cpp tree_bag.cpp \
    searchable_array_bag.cpp searchable_tree_bag.cpp set.cpp
cc  -Wall -Werror -Wextra life.c
cc  -Wall -Werror -Wextra bsq.c
```

---

## As 3 fórmulas que você não pode esquecer

```c
// bsq — a recorrência
dp[r][c] = min(dp[r-1][c], dp[r][c-1], dp[r-1][c-1]) + 1;   // se célula vazia
// canto superior esquerdo = (max_row - max + 1, max_col - max + 1)

// bigint — a soma
while (i >= 0 || j >= 0 || carry > 0) { ... carry = sum / 10; push((sum%10)+'0'); }
// depois: std::reverse

// life — vizinhos
for (i = -1..1) for (j = -1..1) if ((i || j) && dentro_do_tabuleiro) ...
```

---

## Checklist de 30 segundos antes de compilar

### Level 1 — C++ (qualquer um dos três)

- [ ] Forma canônica completa: ctor padrão, ctor de cópia, `operator=`, destrutor
- [ ] `if (this != &other)` no `operator=`, e `return *this`
- [ ] Todo método que só lê tem `const` no fim
- [ ] Todo parâmetro de objeto é `const T&`, não cópia
- [ ] Include guards em todos os `.hpp`
- [ ] `operator<<` de impressão é **função livre** e devolve `std::ostream&`

### `vect2` especificamente
- [ ] `operator*(int, const vect2&)` livre, para `3 * v`
- [ ] `operator[]` nas **duas** versões (`int&` e `const int&`)
- [ ] Sufixo (`v++`) tem `(int)` no parâmetro e faz cópia antes
- [ ] Saída `{x, y}` — com espaço depois da vírgula

### `bigint` especificamente
- [ ] Ctor `bigint(unsigned int)` **não** é `explicit`
- [ ] `carry > 0` na condição do `while`
- [ ] `std::reverse` depois de montar o resultado
- [ ] `- '0'` ao ler, `+ '0'` ao escrever
- [ ] Comparação: **tamanho primeiro**, depois lexicográfica
- [ ] `_remove_leading_zeros()` no ctor de string e no `<<=`

### `polyset` especificamente
- [ ] Não alterou os headers dados (`virtual public bag` intacto)
- [ ] Ctor de cópia delega: `: array_bag(other)`
- [ ] `operator=` delega: `array_bag::operator=(other)`
- [ ] `has(int) const` — com o `const`, senão a classe continua abstrata
- [ ] `set` **não** herda de nada e **não** deleta o bag
- [ ] `insert(int*, int)` também filtra duplicata
- [ ] Os 6 arquivos na linha de compilação

### Level 2 — C

### `life` especificamente
- [ ] `if (draw) b[y][x] = 1;` **fora** da cadeia de `else if`
- [ ] Clamp na própria condição: `&& y > 0`, `&& y < h - 1`, etc.
- [ ] Tabuleiro **novo** a cada iteração + `free` do antigo
- [ ] `(i || j)` para pular o centro
- [ ] `putchar('0')` — algarismo zero, não letra O
- [ ] `putchar(' ')` para morta, `putchar('\n')` no fim de cada linha
- [ ] `ac != 4` → `return 1`
- [ ] Só `putchar` para imprimir (nada de `printf`)

### `bsq` especificamente
- [ ] `map error\n` no **stderr**
- [ ] `fscanf(...) != 4`
- [ ] `if (file) fclose(fp)` — nunca fechar `stdin`
- [ ] Cortar o `\n` de cada linha do `getline`
- [ ] `free(line)` em **todos** os caminhos de erro
- [ ] `free(extra)` mesmo quando o `getline` final falha
- [ ] `map->grid = NULL` no `free_map`
- [ ] `>` estrito ao guardar o max
- [ ] As 7 validações: rows > 0, 4 campos, 3 chars distintos, 3 imprimíveis,
      larguras iguais, só chars declarados, sem linha sobrando
- [ ] Separador `\n` entre múltiplos mapas

---

## Os 6 erros que mais reprovam

1. **Warning virando erro.** `-Werror` não perdoa: variável não usada, parâmetro
   ignorado, comparação `int` vs `size_t`. Compile cedo e compile sempre.
2. **Esquecer o `const`.** No Level 1 isso não gera saída errada — gera erro de
   compilação em cascata, que é pior sob pressão.
3. **Prefixo/sufixo trocado.** O único erro do `vect2` que compila e passa
   despercebido.
4. **Mexer no mesmo buffer no `life`.** Gera saída plausível mas errada da 1ª
   geração em diante.
5. **Esquecer uma validação no `bsq`.** Cada uma vale um mapa de teste.
6. **Vazamento de memória.** `valgrind -q --leak-check=full` em tudo, sempre.

---

## Estratégia dos 5 primeiros minutos da prova

1. Leia o subject **inteiro**, incluindo os exemplos de saída.
2. Abra o `main.cpp` (Level 1) — ele é o contrato real, mais preciso que o subject.
3. Escreva o header inteiro **antes** de qualquer implementação.
4. Compile o header sozinho com um `main` vazio. Se não compilar, é bem mais fácil
   consertar agora do que com 150 linhas em cima.
5. Implemente na ordem do header, de cima para baixo, sem pular.
6. Compile a cada ~30 linhas. Nunca escreva 150 linhas e compile no fim.

## Se der branco

1. Lembre a frase-âncora do exercício.
2. Escreva o **núcleo** primeiro (`operator+`, `dp = min3+1`, `read_input`...),
   nem que seja fora de ordem.
3. Deduza as derivações a partir dele pelas regras mecânicas.
4. Preencha o boilerplate (canônicas, includes, guards) por último — é o que
   você menos precisa lembrar, porque é o mais padronizado.
