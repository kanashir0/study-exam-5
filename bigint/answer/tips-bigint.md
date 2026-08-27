# 04 · bigint — Level 1 · dificuldade 3/5

> **Frase-âncora:** *"É uma string sem zeros à esquerda; soma com carry, e todo o resto delega"*

---

## 1. A proposta

Criar uma classe `bigint` que guarda um **inteiro sem sinal de precisão
arbitrária** — um número maior do que cabe em qualquer tipo nativo. Ele precisa
suportar:

- **soma**: `a + b`, `c += a`, `++b`, `b++`
- **comparação**: `> < >= <= == !=`
- **digitshift**: como bitshift, mas deslocando **dígitos em base 10**
  → `42 << 3 == 42000` (multiplica por 1000)
  → `1337 >> 2 == 13` (divide por 100, jogando fora o resto)
- **impressão** com `<<`, em base 10, **sem zeros à esquerda**

O `main.cpp` já vem pronto e é o contrato.

### O detalhe que confunde todo mundo

O `operator<<` aparece com **dois significados diferentes** no mesmo exercício:

```cpp
std::cout << b;    // impressão: função LIVRE, ostream& operator<<(ostream&, const bigint&)
b << 10;           // digitshift: MÉTODO,       bigint operator<<(int) const
```
Não há conflito: as assinaturas são diferentes (o primeiro operando é um
`ostream`, o segundo é um `bigint`). Mas você precisa escrever os dois.

## 2. O que está sendo testado

| Competência | Onde aparece |
|---|---|
| Escolha de representação de dados | string vs vetor de dígitos — a decisão define todo o resto |
| Algoritmo de soma com carry | `operator+` |
| Comparação de números de tamanhos diferentes | primeiro compara o comprimento, depois o conteúdo |
| Manutenção de invariante | "nunca tem zero à esquerda" precisa valer **sempre** |
| Conversão implícita | `a + 42` e `(const bigint)2` só funcionam se o ctor **não** for `explicit` |
| Sobrecarga por tipo de parâmetro | `<<=(int)` e `<<=(const bigint&)` coexistem |
| Delegação para reduzir código | `+=` usa `+`, `<<` usa `<<=`, `<` usa `>` |

O ponto conceitual central: **a invariante**. Se você garantir que
`_digits` nunca tem zero à esquerda, então:

- a impressão é só imprimir a string;
- a comparação vira "quem tem mais dígitos é maior; empatou, compara texto";
- a igualdade vira comparação direta de string.

Uma invariante bem escolhida elimina três funções de complicação. É exatamente
isso que o exercício quer que você perceba.

## 3. Existem duas versões no repositório — qual decorar?

| | `v1` — `std::vector<unsigned int>` | `v2` — `std::string` |
|---|---|---|
| Ordem dos dígitos | invertida (menos significativo primeiro) | natural (como se escreve) |
| Linhas do `.cpp` | 183 | 158 |
| Impressão | precisa de `const_reverse_iterator` | `out << _digits;` |
| Comparação | loop reverso manual | `_digits > other._digits` (1 linha) |
| Shift | `insert`/`erase` no **começo** do vetor | `+=` e `erase` no **fim** da string |
| Risco de errar a ordem | **alto** (tudo é ao contrário) | baixo |
| Bug de over-shift | **sim** (veja §6) | não |

### Recomendação: decore a `v2` (string)

Motivos:

1. **A ordem dos dígitos é a natural.** Na `v1` tudo é invertido — `<<` insere no
   `begin()` do vetor, o que parece "à esquerda" mas é o dígito **menos**
   significativo. Sob pressão, essa inversão é o erro mais provável da prova toda.
2. **A comparação cai de 8 linhas para 1.** Com duas strings de mesmo comprimento
   e sem zeros à esquerda, `"1337" > "1300"` já dá a resposta correta pela ordem
   lexicográfica.
3. **A impressão cai de 7 linhas para 1.**
4. **Ela não tem o bug de over-shift** que a `v1` tem.

O resto deste guia usa a `v2`.

## 4. O núcleo → e o que ele puxa

```
   ┌───────────────────────────────────────────────────────────┐
   │  NÚCLEO / INVARIANTE:                                     │
   │  _digits é uma std::string em ordem natural,              │
   │  SEMPRE sem zeros à esquerda ("0" quando é zero)          │
   └──────────────────────┬────────────────────────────────────┘
                          │
        ┌─────────────────┼──────────────────┬───────────────────┐
        ▼                 ▼                  ▼                   ▼
   IMPRESSÃO         COMPARAÇÃO           SOMA               SHIFT
   out << _digits    tamanho difere?      2 índices do fim   <<= : += "000"
   (1 linha)         → maior string       carry = sum/10     >>= : erase no fim
                     ganha                push (sum%10)+'0'
                     senão: compara       reverse no final       │
                     texto direto                                │
        │                 │                  │                   │
        ▼                 ▼                  ▼                   ▼
   nada deriva      < = other > *this   += usa +          << usa <<=
                    >= = !(<)           ++pre usa +       >> usa >>=
                    <= = !(>)           ++pos copia,      <<=(bigint) parseia
                    == = strings iguais        depois usa +      e chama <<=(int)
                    != = !(==)                          >>=(bigint) idem
```

### As 3 regras mecânicas de delegação

**Regra A — Comparação: escreva só o `>`, o resto sai de graça.**
```cpp
bool bigint::operator<(const bigint& o)  const { return o > *this; }   // inverte os lados
bool bigint::operator>=(const bigint& o) const { return !(*this < o); }
bool bigint::operator<=(const bigint& o) const { return !(*this > o); }
bool bigint::operator!=(const bigint& o) const { return !(*this == o); }
```
Só `>` e `==` têm lógica de verdade. As outras 4 são uma linha cada.

**Regra B — Composto faz o trabalho, o não-composto copia.**
Nos shifts é ao contrário do `vect2`! Aqui o `<<=` tem a lógica e o `<<` delega:
```cpp
bigint bigint::operator<<(int i) const { bigint r(*this); r <<= i; return r; }
```
> Mnemônico: **na soma, o `+` tem a lógica; nos shifts, o `<<=` tem a lógica.**
> Motivo: shift é modificação in-place natural (mexer na string), soma não.

**Regra C — A versão que recebe `bigint` parseia e delega para a que recebe `int`.**
```cpp
bigint& bigint::operator<<=(const bigint& other) {
	std::istringstream iss(other._digits);
	int shift;
	iss >> shift;
	return *this <<= shift;     // delega para a versão int
}
```

## 5. Roteiro de digitação

```
bigint.hpp
  1. #ifndef + includes: <iostream> <algorithm> <sstream> <string>
  2. private: std::string _digits;  +  void _remove_leading_zeros();
  3. public: 4 ctors (vazio, unsigned int, string, cópia) + destrutor
  4. operator=
  5. + e +=
  6. ++pre e ++pos
  7. > < >= <= == !=          (6 comparações)
  8. << >> <<= >>= (int)      (4 shifts int)
  9. <<= >>= (const bigint&)  (2 shifts bigint)
 10. getDigits() const
 11. };  fora: ostream& operator<<(ostream&, const bigint&)
 12. #endif

bigint.cpp — mesma ordem
```

**Conta de conferência: 4 ctors + 1 dtor + op= + 2 soma + 2 incremento +
6 comparação + 6 shift + 1 getter + 1 helper + 1 livre = 25 funções.**

## 6. O código de referência (v2, comentado)

```cpp
#include "bigint.hpp"

// ---------------- construtores ----------------
bigint::bigint(void) : _digits("0") {}

// NÃO pode ser explicit: 'b + 42' depende desta conversão implícita int → bigint
bigint::bigint(unsigned int value) {
	std::stringstream ss;
	ss << value;             // jeito C++98 de converter número → string
	_digits = ss.str();
}

bigint::bigint(const std::string& value) {
	if (value.empty())
		throw std::invalid_argument("invalid input");
	std::string::const_iterator start = value.begin();
	std::string::const_iterator end = value.end();
	while (start != end) {
		if (!std::isdigit(*start))
			throw std::invalid_argument("invalid input");
		++start;
	}
	_digits = value;
	_remove_leading_zeros();     // aqui a invariante é imposta
}

// o guardião da invariante
void bigint::_remove_leading_zeros(void) {
	std::string::size_type pos = _digits.find_first_not_of('0');
	if (pos == std::string::npos)   // string toda de zeros ("000")
		_digits = "0";
	else
		_digits.erase(0, pos);      // apaga do início até o 1º não-zero
}

bigint::bigint(const bigint& other) : _digits(other._digits) {}
bigint::~bigint(void) {}

bigint& bigint::operator=(const bigint& other) {
	if (this != &other)
		_digits = other._digits;
	return *this;
}

// ---------------- soma: O CORAÇÃO DO EXERCÍCIO ----------------
bigint bigint::operator+(const bigint& other) const {
	std::string result;
	int i = _digits.size() - 1;         // começa pelo ÚLTIMO caractere = unidade
	int j = other._digits.size() - 1;
	int carry = 0;

	// a condição tem 3 partes: sobrou dígito meu, dele, OU sobrou carry
	while (i >= 0 || j >= 0 || carry > 0) {
		int digit1 = (i >= 0) ? _digits[i--] - '0' : 0;   // '7'-'0' = 7
		int digit2 = (j >= 0) ? other._digits[j--] - '0' : 0;
		int sum = digit1 + digit2 + carry;
		carry = sum / 10;                                 // 0 ou 1
		result.push_back((sum % 10) + '0');               // 7+'0' = '7'
	}
	std::reverse(result.begin(), result.end());  // foi montado ao contrário
	return bigint(result);                       // o ctor de string normaliza
}

bigint& bigint::operator+=(const bigint& other) { *this = *this + other; return *this; }

// ---------------- incremento ----------------
bigint& bigint::operator++(void) { *this = *this + bigint(1); return *this; }
bigint  bigint::operator++(int)  { bigint temp(*this); *this = *this + bigint(1); return temp; }

// ---------------- comparação ----------------
// só esta tem lógica de verdade
bool bigint::operator>(const bigint& other) const {
	if (_digits.size() != other._digits.size())
		return _digits.size() > other._digits.size();  // mais dígitos = maior
	return _digits > other._digits;   // mesmo tamanho: ordem lexicográfica resolve
}

bool bigint::operator<(const bigint& o)  const { return o > *this; }
bool bigint::operator>=(const bigint& o) const { return !(*this < o); }
bool bigint::operator<=(const bigint& o) const { return !(*this > o); }
bool bigint::operator==(const bigint& o) const { return _digits == o._digits; }
bool bigint::operator!=(const bigint& o) const { return !(*this == o); }

// ---------------- shifts ----------------
// os não-compostos delegam para os compostos
bigint bigint::operator<<(int i) const { bigint result(*this); result <<= i; return result; }
bigint bigint::operator>>(int i) const { bigint result(*this); result >>= i; return result; }

bigint& bigint::operator<<=(int i) {
	if (i <= 0)
		return *this;
	_digits += std::string(i, '0');   // "42" + "000" = "42000"
	_remove_leading_zeros();          // corrige o caso "0" << 3 = "0000"
	return *this;
}

bigint& bigint::operator>>=(int i) {
	if (i <= 0)
		return *this;
	if ((size_t)i >= _digits.size())
		_digits = "0";                     // deslocou tudo → sobra zero
	else
		_digits.erase(_digits.size() - i); // apaga os i últimos: "1337" → "13"
	return *this;
}

// versões que recebem bigint: parseiam e delegam
bigint& bigint::operator<<=(const bigint& other) {
	std::istringstream iss(other._digits);
	int shift;
	iss >> shift;
	return *this <<= shift;
}

bigint& bigint::operator>>=(const bigint& other) {
	std::istringstream iss(other._digits);
	int shift;
	iss >> shift;
	return *this >>= shift;
}

// ---------------- getter e impressão ----------------
const std::string& bigint::getDigits(void) const { return _digits; }

std::ostream& operator<<(std::ostream& out, const bigint& n) {
	out << n.getDigits();
	return out;
}
```

### Por que a comparação lexicográfica funciona

`"1337" > "1300"`? O C++ compara caractere a caractere: `'1'=='1'`, `'3'=='3'`,
`'3' > '0'` → verdadeiro. Como `'0'..'9'` estão em ordem na tabela ASCII, comparar
texto **é** comparar número — **desde que as duas strings tenham o mesmo
comprimento e nenhum zero à esquerda**. É a invariante pagando dividendos.

Sem a invariante, `"0042"` vs `"42"` teria tamanhos diferentes e o `>` diria que
42 < 42. Por isso `_remove_leading_zeros` não é cosmético: ele sustenta a
comparação inteira.

## 7. Armadilhas

| # | Armadilha | Sintoma | Correção |
|---|---|---|---|
| 1 | `explicit` no ctor `bigint(unsigned int)` | `((b << 10) + 42)` não compila: *"no match for operator+ (bigint, int)"* | Deixar implícito (o `(const bigint)2` do main é um cast direto e funcionaria mesmo com `explicit` — quem quebra é o `+ 42`) |
| 2 | Esquecer `carry > 0` na condição do `while` | `999 + 1` dá `000` em vez de `1000` | As 3 condições: `i >= 0 \|\| j >= 0 \|\| carry > 0` |
| 3 | Esquecer o `std::reverse` | Números invertidos na saída | Montou do fim pro começo, tem que virar |
| 4 | Confundir `_digits[i] - '0'` com `_digits[i]` | Soma valores ASCII (48+) | `- '0'` na leitura, `+ '0'` na escrita |
| 5 | Comparar sem checar o tamanho primeiro | `"9" > "1000"` daria true | Tamanho primeiro, sempre |
| 6 | Não normalizar zeros à esquerda | Comparação e `==` quebram | `_remove_leading_zeros()` no ctor de string |
| 7 | Colocar a lógica no `<<` em vez do `<<=` | Funciona, mas duplica código e dá divergência | `<<=` tem a lógica, `<<` copia e delega |
| 8 | `std::isdigit` sem `<cctype>` | Pode não compilar em outra máquina | Adicione `#include <cctype>` no `.hpp` |
| 9 | Esquecer `<algorithm>` (para `std::reverse`) | Não compila | Está na lista de includes do header |
| 10 | Over-shift (`1234 >> 10`) sem tratamento | String vazia → imprime nada | `if (i >= size) _digits = "0";` |

### Os dois bugs que existem no repositório hoje

Testados e confirmados:

**Bug 1 — over-shift (só na `v1`):**
```cpp
bigint x(1234);
std::cout << "[" << (x >> 10) << "]";   // v1 imprime []  ← errado, deveria ser [0]
                                        // v2 imprime [0] ← correto
```
Na `v1`, o loop `while (i-- > 0 && !_digits.empty()) erase(begin())` esvazia o
vetor. Vetor vazio → `<<` não imprime nada, e `== bigint(0)` dá falso.

**Bug 2 — shift de zero (nas duas versões):**
```cpp
bigint z(0);
std::cout << "[" << (z << 3) << "]";    // imprime [0000]  ← errado, deveria ser [0]
```

**Nenhum dos dois aparece no `main` oficial**, então o exercício passa mesmo com
eles. Mas na `v2` as duas correções são 4 linhas (os `if (i <= 0)` e o
`_remove_leading_zeros()` no `<<=`, já incluídos no código acima) e a saída do
`main` oficial continua **byte a byte idêntica**. Decore já corrigido: custa nada
e te protege se o avaliador testar um caso extra.

## 8. Auto-teste (30 segundos)

```bash
c++ -Wall -Werror -Wextra -std=c++98 main.cpp bigint.cpp -o bigint && ./bigint
```

Saída correta (confirmada):
```
a: 42
b: 21
c: 0
d: 1337
e: 1337
a + b = 63
(c += a) = 42

b = 21
++b = 22
b++ = 22
b = 23

((b << 10) + 42) = 230000000042
(d <<= 4) = 13370000
(d >>= 2) = 133700
(d <<= 2) = 13370000

a = 42
d = 13370000
(d < a) = 0
(d > a) = 1
(d == a) = 0
(d != a) = 1
(d == d) = 1
(d <= a) = 0
(d >= a) = 1

(x << 2) --> 123400
(x >>= 2) --> 12
```

### As 3 linhas que mais denunciam erro

```cpp
std::cout << "a + b = " << a + b;                  // 63 — soma básica
std::cout << ((b << 10) + 42);                     // 230000000042 — shift + soma
                                                   // com tamanhos MUITO diferentes
std::cout << (d >>= (const bigint)2);              // 133700 — testa o >>=(bigint)
                                                   // E a conversão implícita
```

A do meio é a mais valiosa: `23 << 10` vira um número de 12 dígitos, e somar `42`
nele exerce o `while` com `i` e `j` de tamanhos completamente diferentes. Se essa
sair certa, sua soma está certa.

### Teste extra (30 s) para os casos de borda

```cpp
bigint x(1234);
std::cout << (x >> 10) << std::endl;   // 0                      ← over-shift
bigint z(0);
std::cout << (z << 3) << std::endl;    // 0                      ← shift de zero
bigint n(999);
std::cout << (n + 1) << std::endl;     // 1000                   ← carry final
bigint big(std::string("99999999999999999999"));
std::cout << (big + big) << std::endl; // 199999999999999999998  ← precisão arbitrária
std::cout << (big + 1) << std::endl;   // 100000000000000000000  ← carry em cascata
```

Todos confirmados na versão corrigida. As duas últimas linhas são o motivo de o
exercício existir: `99999999999999999999` não cabe em `unsigned long long`, e o
`bigint` soma sem perder um dígito.
