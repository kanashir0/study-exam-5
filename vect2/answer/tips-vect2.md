# 01 · vect2 — Level 1 · dificuldade 1/5

> **Frase-âncora:** *"3 aritméticos → 3 compostos → 4 incrementos → 1 unário → 2 comparações → 2 colchetes → 2 livres"*

---

## 1. A proposta

Criar uma classe `vect2` que representa um vetor matemático de dimensão 2 com
componentes `int`, e fazer ela se comportar como se fosse um tipo nativo da
linguagem. Ou seja: `v1 + v2`, `v * 3`, `3 * v`, `++v`, `-v`, `v[0]`, `v1 == v2`
e `std::cout << v` devem todos funcionar.

O `main.cpp` já vem pronto no diretório e é o seu contrato: **se ele compilar e
imprimir os valores certos, você passou**. Não há nada além disso.

Saída obrigatória do `<<`: `{x, y}` — exatamente igual a
`s << "{" << v[0] << ", " << v[1] << "}"`. Chaves, vírgula e **um espaço** depois
da vírgula.

## 2. O que está sendo testado

| Competência | Onde aparece no exercício |
|---|---|
| Forma canônica ortodoxa | ctor padrão, ctor de cópia, `operator=`, destrutor |
| Sobrecarga de operador como método | `+`, `-`, `*`, `+=`, `==`, `[]`... |
| Sobrecarga como função livre | `operator<<` e `int * vect2` — **não podem ser métodos** |
| Diferença prefixo vs sufixo | `++v` retorna referência, `v++` retorna cópia |
| `const` correctness | `v3` no main é `const` → precisa de `operator[] const` e métodos `const` |
| Retorno por valor vs por referência | `+` devolve objeto novo; `+=` devolve `*this` |

O ponto crítico e mais "avaliado" do exercício: **entender por que
`3 * v` não pode ser método da classe.** Um método `operator*` tem o objeto à
esquerda; em `3 * v` o operando da esquerda é um `int`, que não é sua classe.
Logo, `int * vect2` **tem que ser uma função livre**, declarada no `.hpp` fora
da classe.

## 3. O núcleo → e o que ele puxa

```
                        ┌───────────────────────────┐
                        │  NÚCLEO: operator+        │
                        │  return vect2(_x + o._x,  │
                        │               _y + o._y); │
                        └────────────┬──────────────┘
                                     │  troque o sinal / o operando
                     ┌───────────────┼───────────────┐
                     ▼               ▼               ▼
              operator-       operator*(int)   operator-() unário
              (_x - o._x)     (_x * scalar)    (vect2(-_x, -_y))
                     │
                     │  regra dos compostos:
                     │  *this = *this OP other;  return *this;
                     ▼
              operator+=   operator-=   operator*=
                     │
                     │  regra do incremento:
                     │  prefixo → muda e devolve vect2&
                     │  sufixo  → copia, muda, devolve a cópia (vect2, sem &)
                     ▼
              ++v   v++   --v   v--
```

Se você lembrar **só** de `operator+`, você reconstrói `-`, `*`, os três
compostos e o unário. São 7 das 21 funções vindas de uma só.

### As 4 regras mecânicas

**Regra 1 — Aritmético binário:** devolve **objeto novo**, é `const`, recebe `const vect2&`.
```cpp
vect2 vect2::operator+(const vect2& other) const {
	return vect2(_x + other._x, _y + other._y);
}
```

**Regra 2 — Composto (`OP=`):** devolve **`vect2&`**, não é `const`, reusa o binário.
```cpp
vect2& vect2::operator+=(const vect2& other) {
	*this = *this + other;
	return *this;
}
```

**Regra 3 — Incremento:** prefixo tem parâmetro vazio, sufixo tem um `int` fantasma.
```cpp
vect2& vect2::operator++(void)   { _x += 1; _y += 1; return *this; }        // ++v
vect2  vect2::operator++(int)    { vect2 t(*this); _x += 1; _y += 1; return t; } // v++
```
> Mnemônico: **"prefixo é rápido (devolve referência), sufixo é lento (faz cópia)"**.
> É exatamente por isso que em C++ se prefere `++it` a `it++`.

**Regra 4 — Acesso `[]`:** sempre **duas** versões, a não-const devolve `int&`
(para permitir `v[1] = 12;`) e a const devolve `const int&`.

## 4. Roteiro de digitação

Sempre nesta ordem, de cima para baixo, sem voltar.

### `vect2.hpp` (52 linhas)
```
1. #ifndef / #define / #include <iostream>
2. class vect2 { private: int _x; int _y;
3. public: 4 canônicas (default, (int,int), cópia, ~)
4. operator=
5. + - *(int)        ← 3 aritméticos
6. += -= *=          ← 3 compostos
7. ++ pre, ++ pos, -- pre, -- pos   ← 4 incrementos
8. operator-() const ← 1 unário
9. == !=             ← 2 comparações
10. int& [] / const int& [] const   ← 2 colchetes
11. getX() const / getY() const
12. };  fora da classe: operator<< e operator*(int, const vect2&)  ← 2 livres
13. #endif
```

### `vect2.cpp` (126 linhas)
Mesma ordem do header. Cada função é 1 a 4 linhas.

**Conte enquanto digita: 3 → 3 → 4 → 1 → 2 → 2 → 2.** Se o total não bater,
falta alguma coisa.

## 5. O código de referência (comentado)

```cpp
// ---------- canônicas: os 4 obrigatórios ----------
vect2::vect2(void) : _x(0), _y(0) {}
vect2::vect2(int x, int y) : _x(x), _y(y) {}
vect2::vect2(const vect2& other) : _x(other._x), _y(other._y) {}
vect2::~vect2(void) {}

vect2& vect2::operator=(const vect2& other) {
	if (this != &other) {        // proteção contra auto-atribuição: v = v
		_x = other._x;
		_y = other._y;
	}
	return *this;                // devolve *this para permitir a = b = c
}

// ---------- 3 aritméticos: objeto novo, método const ----------
vect2 vect2::operator+(const vect2& other) const { return vect2(_x + other._x, _y + other._y); }
vect2 vect2::operator-(const vect2& other) const { return vect2(_x - other._x, _y - other._y); }
vect2 vect2::operator*(const int scalar) const   { return vect2(_x * scalar,   _y * scalar);   }

// ---------- 3 compostos: reusam o binário, devolvem referência ----------
vect2& vect2::operator+=(const vect2& other) { *this = *this + other;  return *this; }
vect2& vect2::operator-=(const vect2& other) { *this = *this - other;  return *this; }
vect2& vect2::operator*=(const int scalar)   { *this = *this * scalar; return *this; }

// ---------- função LIVRE: escalar à esquerda ----------
// Não é método! Delega para o método invertendo a ordem.
vect2 operator*(const int scalar, const vect2& v) { return v * scalar; }

// ---------- 4 incrementos ----------
vect2& vect2::operator++(void) { _x += 1; _y += 1; return *this; }
vect2  vect2::operator++(int)  { vect2 temp(*this); _x += 1; _y += 1; return temp; }
vect2& vect2::operator--(void) { _x -= 1; _y -= 1; return *this; }
vect2  vect2::operator--(int)  { vect2 temp(*this); _x -= 1; _y -= 1; return temp; }

// ---------- 1 unário ----------
vect2 vect2::operator-(void) const { return vect2(-_x, -_y); }

// ---------- 2 comparações ----------
bool vect2::operator==(const vect2& other) const { return (_x == other._x && _y == other._y); }
bool vect2::operator!=(const vect2& other) const { return !(*this == other); }

// ---------- 2 colchetes ----------
int& vect2::operator[](size_t index) {
	if (index == 0) return _x;
	return _y;                    // subject: "no bound checking is required"
}
const int& vect2::operator[](size_t index) const {
	if (index == 0) return _x;
	return _y;
}

// ---------- getters (necessários para o << livre ler os privados) ----------
int vect2::getX() const { return _x; }
int vect2::getY() const { return _y; }

// ---------- função LIVRE: impressão ----------
std::ostream& operator<<(std::ostream& out, const vect2& v) {
	out << "{" << v.getX() << ", " << v.getY() << "}";
	return out;                   // devolve o stream para permitir encadear <<
}
```

## 6. Armadilhas

| # | Armadilha | Sintoma | Correção |
|---|---|---|---|
| 1 | Fazer `operator*(int, vect2)` como método | `v2 = 3 * v2;` não compila | Declarar como função livre no `.hpp`, fora da classe |
| 2 | Esquecer `operator[] const` | `v3[1]` (v3 é `const`) não compila | Escrever as duas versões, sempre |
| 3 | Esquecer o `const` no final dos métodos | `const vect2 v3` não consegue chamar nada | `+ - * == != []` e getters são todos `const` |
| 4 | Prefixo e sufixo trocados | `v4++` imprime o valor já incrementado | Sufixo = `(int)` no parâmetro + cópia antes |
| 5 | `operator+=` devolvendo `vect2` em vez de `vect2&` | Neste `main` a saída sai igual — passa despercebido, mas é forma canônica errada e faz cópia à toa | Compostos **sempre** `vect2&` + `return *this` |
| 6 | Formato do `<<` | `{1,2}` em vez de `{1, 2}` | Espaço depois da vírgula |
| 7 | `operator<<` sem devolver o stream | `cout << v << endl;` não compila | `return out;` |
| 8 | Usar `throw std::out_of_range` sem `#include <stdexcept>` | Pode não compilar em outra máquina | O subject diz que **não precisa** de bound checking — não lance exceção |

### Sobre a armadilha 8

A solução do repositório usa `throw std::out_of_range(...)` no `operator[]`, e
compila **só porque `<iostream>` acaba incluindo `<stdexcept>` indiretamente**
neste compilador. Isso é sorte, não garantia. Como o subject diz literalmente
*"no bound cheking is required"*, o mais seguro é o `return _y;` mostrado acima:
menos linhas para decorar e zero risco de include faltando.

O mesmo vale para `size_t` no `.hpp`: vem de `<iostream>` por tabela. Se quiser
blindar, use `unsigned int` no lugar de `size_t` — o `main` passa `0` e `1`
literais, funciona igual.

## 7. Auto-teste (30 segundos)

```bash
c++ -Wall -Werror -Wextra -std=c++98 main.cpp vect2.cpp -o vect2 && ./vect2
```

Saída correta (confirmada):
```
v1: {0, 0}
v1: {0, 0}
v2: {1, 2}
v3: {1, 2}
v4: {1, 2}

v4++: {1, 2}
++v4: {3, 4}
v4--: {3, 4}
--v4: {1, 2}

v2: {2, 4}
v1: {-2, -4}
v2: {20, 40}
v1: {-84, -168}
v1: {-84, -168}

v1: {-84, -168}
v2: {20, 40}
-v2: {-20, -40}

v1[1]: -168
v1[1]: 12
v3[1]: 2

v1 == v3: 0
v1 == v1: 1
v1 != v3: 1
v1 != v1: 0
```

### As 4 linhas do main que mais denunciam erro

```cpp
std::cout << "v4++: " << v4++ << std::endl;  // {1, 2} — se sair {2, 3}, sufixo errado
v2 = 3 * v2;                                 // não compila se faltar o operator* livre
v1[1] = 12;                                  // não compila se [] não devolver int&
std::cout << "v3[1]: " << v3[1] << ...;      // não compila se faltar o [] const (v3 é const)
```

Três das quatro são **erros de compilação**, não de saída. Isso é típico do vect2:
se compilou, quase certamente está certo. O único erro silencioso de verdade é o
prefixo/sufixo trocado.
