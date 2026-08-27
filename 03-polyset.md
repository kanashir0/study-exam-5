# 03 · polyset — Level 1 · dificuldade 2.5/5

> **Frase-âncora:** *"Herdo, delego, e só acrescento `has`. O `set` embrulha: `insert` filtra, o resto repassa"*

---

## 1. A proposta

O diretório já vem com 4 classes prontas (**você não escreve nenhuma delas**):

| Classe dada | O que é |
|---|---|
| `bag` | classe abstrata pura: `insert(int)`, `insert(int*, int)`, `print()`, `clear()` |
| `searchable_bag` | abstrata: herda `bag` e acrescenta `virtual bool has(int) const = 0` |
| `array_bag` | implementação de `bag` com array dinâmico |
| `tree_bag` | implementação de `bag` com árvore binária de busca |

**Parte 1:** criar `searchable_array_bag` e `searchable_tree_bag`, que herdam da
implementação concreta *e* da interface `searchable_bag`, implementando o `has`.

**Parte 2:** criar a classe `set`, que **embrulha** um `searchable_bag` e o
transforma em conjunto — ou seja, filtra duplicatas na inserção.

Você escreve **6 arquivos**: `searchable_array_bag.{hpp,cpp}`,
`searchable_tree_bag.{hpp,cpp}`, `set.{hpp,cpp}`. Total: ~156 linhas, o menor
volume de código do Level 1.

O subject exige: *"All your classes should follow the orthodox canonical form.
Don't forget the consts."*

## 2. O que está sendo testado

| Competência | Onde aparece |
|---|---|
| Herança múltipla + diamante virtual | `searchable_array_bag : public array_bag, public searchable_bag` |
| Implementar interface abstrata pura | `has(int) const` |
| Forma canônica ortodoxa com herança | ctor de cópia que **delega para a base** |
| `protected` vs `private` | `has` acessa `data`/`size` da base, que são `protected` |
| Polimorfismo por ponteiro de base | o `main` usa `searchable_bag *t = new searchable_tree_bag;` |
| Composição vs herança | `set` **não herda** de nada — ele *tem* um ponteiro |
| Percurso de BST | `has` da árvore desce comparando |

### O diamante, explicado uma vez só

```
              bag  (abstrata)
             ╱   ╲          ← ambas herdam com  "virtual public bag"
            ╱     ╲
    array_bag     searchable_bag  (abstrata)
            ╲     ╱
             ╲   ╱          ← herança múltipla normal (sem virtual)
     searchable_array_bag
```

Sem `virtual`, `searchable_array_bag` teria **duas cópias** de `bag` dentro dele e
o compilador reclamaria de ambiguidade em toda chamada a `insert`/`print`/`clear`.

**A boa notícia:** os `virtual public bag` **já estão escritos** nos headers que a
prova te dá (`array_bag.hpp`, `tree_bag.hpp`, `searchable_bag.hpp`). Você não
precisa lembrar de colocá-los — precisa lembrar de **não apagá-los**. Nas suas
duas classes, a herança é simples: `public array_bag, public searchable_bag`.

## 3. O núcleo → e o que ele puxa

```
    ┌────────────────────────────────────────────────────────┐
    │  NÚCLEO 1 (parte 1):                                   │
    │  "Cada searchable_X = forma canônica que delega        │
    │   para X + o método has"                               │
    └───────────────────────┬────────────────────────────────┘
                            │
          ┌─────────────────┴─────────────────┐
          ▼                                   ▼
  searchable_array_bag                searchable_tree_bag
    ctor  : array_bag()                 ctor  : tree_bag()
    cópia : array_bag(other)            cópia : tree_bag(other)
    op=   : array_bag::operator=        op=   : tree_bag::operator=
    ~     : {}                          ~     : {}
    has   : for i < size                has   : while (current)
              if data[i]==item                   desce l se menor
                return true                      desce r se maior
            return false                         senão true

    ┌────────────────────────────────────────────────────────┐
    │  NÚCLEO 2 (parte 2):                                   │
    │  "set guarda um searchable_bag*; insert filtra com     │
    │   !has(), todo o resto é repasse de 1 linha"           │
    └───────────────────────┬────────────────────────────────┘
                            ▼
              insert(int)        → if (bag && !has(item)) bag->insert(item)
              insert(int*, int)  → mesmo, dentro de um for
              print / clear / has → (*bag).método()
              get_bag()          → return *bag
```

Os dois núcleos são independentes. Se você lembrar da frase
*"herdo, delego, só acrescento `has`"*, a parte 1 sai inteira. Se lembrar de
*"o set embrulha: insert filtra, o resto repassa"*, a parte 2 sai inteira.

### A única coisa "difícil" de lembrar: delegação no ctor de cópia

```cpp
searchable_array_bag::searchable_array_bag(const searchable_array_bag& other)
    : array_bag(other) {}          // ← a lista de inicialização chama a base
```

Sem isso, o ctor de cópia da base não roda, `data` fica com lixo e o programa
segfaulta. O mesmo padrão no `operator=`:

```cpp
searchable_array_bag& searchable_array_bag::operator=(const searchable_array_bag& other) {
    if (this != &other)
        array_bag::operator=(other);   // ← chamada explícita ao operator= da base
    return *this;
}
```

> Mnemônico: **cópia usa `: base(other)`, atribuição usa `base::operator=(other)`.**
> É a mesma ideia escrita nas duas sintaxes que o C++ oferece.

## 4. Roteiro de digitação

```
 1. searchable_array_bag.hpp   ← include array_bag.hpp + searchable_bag.hpp
 2. searchable_array_bag.cpp   ← 4 canônicas + has (for)
 3. searchable_tree_bag.hpp    ← idem, trocando array por tree
 4. searchable_tree_bag.cpp    ← 4 canônicas + has (while descendo)
 5. set.hpp                    ← searchable_bag* bag; ctor privado; 6 métodos
 6. set.cpp                    ← 4 canônicas + 6 métodos de 1 linha
```

Os arquivos 3 e 4 são **cópia literal** dos 1 e 2 com `array` → `tree`, exceto o
corpo do `has`. Escreva o par do array primeiro, depois copie mentalmente.

## 5. O código de referência (comentado)

### `searchable_array_bag.hpp`
```cpp
#ifndef SEARCHABLE_ARRAY_BAG_HPP
#define SEARCHABLE_ARRAY_BAG_HPP

#include "array_bag.hpp"
#include "searchable_bag.hpp"

// herança múltipla: a implementação (array_bag) + a interface (searchable_bag)
class searchable_array_bag : public array_bag, public searchable_bag {
	public:
		searchable_array_bag();
		searchable_array_bag(const searchable_array_bag& other);
		~searchable_array_bag();

		searchable_array_bag& operator=(const searchable_array_bag& other);

		bool has(int item) const;   // o const é obrigatório: a base declara const
};

#endif
```

### `searchable_array_bag.cpp`
```cpp
#include "searchable_array_bag.hpp"

searchable_array_bag::searchable_array_bag() : array_bag() {}
searchable_array_bag::searchable_array_bag(const searchable_array_bag& other) : array_bag(other) {}
searchable_array_bag::~searchable_array_bag() {}

searchable_array_bag& searchable_array_bag::operator=(const searchable_array_bag& other) {
	if (this != &other)
		array_bag::operator=(other);
	return *this;
}

// busca linear — 'data' e 'size' são protected em array_bag, acessíveis aqui
bool searchable_array_bag::has(int item) const {
	for (int i = 0; i < size; i++) {
		if (data[i] == item)
			return true;
	}
	return false;
}
```

### `searchable_tree_bag.hpp`
Idêntico ao anterior trocando `array` por `tree`:
```cpp
#ifndef SEARCHABLE_TREE_BAG_HPP
#define SEARCHABLE_TREE_BAG_HPP

#include "tree_bag.hpp"
#include "searchable_bag.hpp"

class searchable_tree_bag : public tree_bag, public searchable_bag {
	public:
		searchable_tree_bag();
		searchable_tree_bag(const searchable_tree_bag& other);
		~searchable_tree_bag();

		searchable_tree_bag& operator=(const searchable_tree_bag& other);

		bool has(int item) const;
};

#endif
```

### `searchable_tree_bag.cpp`
```cpp
#include "searchable_tree_bag.hpp"

searchable_tree_bag::searchable_tree_bag() : tree_bag() {}
searchable_tree_bag::searchable_tree_bag(const searchable_tree_bag& other) : tree_bag(other) {}
searchable_tree_bag::~searchable_tree_bag() {}

searchable_tree_bag& searchable_tree_bag::operator=(const searchable_tree_bag& other) {
	if (this != &other)
		tree_bag::operator=(other);
	return *this;
}

// busca em árvore binária de busca: menor vai pra esquerda, maior pra direita
bool searchable_tree_bag::has(int item) const {
	node *current = tree;          // 'tree' e 'node' são protected em tree_bag
	while (current) {
		if (item < current->value)
			current = current->l;
		else if (item > current->value)
			current = current->r;
		else
			return true;           // igual → achou
	}
	return false;                  // caiu num nó nulo → não existe
}
```

### `set.hpp`
```cpp
#ifndef SET_HPP
#define SET_HPP

#include "searchable_bag.hpp"

class set {
	private:
		searchable_bag* bag;   // ponteiro, NÃO dono: o set não aloca nem libera
		set();                 // ctor padrão privado: um set sem bag não faz sentido

	public:
		set(searchable_bag& b);
		set(const set& other);
		~set();

		set&	operator=(const set& other);

		void	insert(int item);
		void	insert(int* items, int size);
		void	print() const;
		void	clear();
		bool	has(int item) const;

		searchable_bag&	get_bag() const;
};

#endif
```

### `set.cpp`
```cpp
#include "set.hpp"

set::set() : bag(0) {}
set::set(searchable_bag& b) : bag(&b) {}   // guarda o endereço do bag recebido

set::set(const set& other) {
	if (other.bag)
		bag = other.bag;    // cópia RASA e proposital: os dois sets compartilham o bag
	else
		bag = 0;
}

set::~set() {}              // não deleta nada: o set não é dono do bag

set& set::operator=(const set& other) {
	if (this != &other) {
		if (other.bag)
			bag = other.bag;
		else
			bag = 0;
	}
	return *this;
}

// ---- a ÚNICA regra do set: não inserir duplicata ----
void set::insert(int item) {
	if (bag && !has(item))
		(*bag).insert(item);
}

void set::insert(int* items, int size) {
	for (int i = 0; i < size; i++)
		if (bag && !has(items[i]))
			(*bag).insert(items[i]);
}

// ---- o resto é repasse puro ----
void set::print() const           { (*bag).print(); }
void set::clear()                 { (*bag).clear(); }
bool set::has(int item) const     { return (*bag).has(item); }
searchable_bag& set::get_bag() const { return *bag; }
```

> **Por que o `set` não é dono do bag:** o `main` cria o bag com `new`, passa por
> referência para o `set`, e depois faz `delete a;` ele mesmo. Se o destrutor do
> `set` também deletasse, seria double free. Cópia rasa e destrutor vazio é o
> comportamento **correto** aqui, não preguiça.

## 6. Armadilhas

| # | Armadilha | Sintoma | Correção |
|---|---|---|---|
| 1 | Apagar/alterar o `virtual public bag` dos headers dados | Erro de ambiguidade em `insert`, `print`, `clear` | Não toque nos arquivos que a prova deu |
| 2 | Esquecer `: array_bag(other)` no ctor de cópia | Segfault ou lixo no `print` | Delegar sempre para a base |
| 3 | Esquecer o `const` em `has(int) const` | "cannot instantiate abstract class" — a classe continua abstrata | A assinatura tem que bater **exatamente** com a da base |
| 4 | Fazer o `set` herdar de `searchable_bag` | Não compila / semântica errada | `set` **contém** um ponteiro, não herda |
| 5 | `delete bag` no destrutor do `set` | Double free ao final do `main` | Destrutor vazio |
| 6 | `insert(int*, int)` sem o filtro de duplicata | Duplicatas entram pelo array | Repetir o `!has()` dentro do `for` |
| 7 | Esquecer um dos 6 arquivos na linha de compilação | Erro de link (`undefined reference`) | Copie a linha de compilação do topo do `main.cpp` |
| 8 | `print() const` sem const no `set` | `tmp.print()` com objeto const não compila | Todos os métodos que só leem levam `const` |

### Duas coisas do `main` que assustam mas estão certas

```cpp
t->clear();
a->clear();
const searchable_array_bag tmp(static_cast<searchable_array_bag &>(*a));
std::cout << "print array const: ";
tmp.print();                     // imprime VAZIO — e está certo
```
O `clear()` veio antes, então o bag copiado está mesmo vazio. Se a sua saída
imprimir vazio aqui, **não é bug**.

```cpp
set sa(*a);
set st(*a);      // ← repare: st também recebe 'a', não 't'
```
Os dois sets embrulham o **mesmo** bag. Por isso `print set a` e `print set t`
imprimem exatamente a mesma coisa no final. Também não é bug seu.

## 7. Auto-teste (30 segundos)

```bash
c++ -Wall -Werror -Wextra -std=c++98 main.cpp array_bag.cpp tree_bag.cpp \
    searchable_array_bag.cpp searchable_tree_bag.cpp set.cpp -o polyset
./polyset 5 3 9 3 1
```

Os pontos a conferir na saída (confirmados):
```
print tree: 1 3 3 5 9        ← BST em ordem: ORDENADO e com duplicata (é um bag)
print array: 5 3 9 3 1       ← array na ordem de inserção
...
tree value to find: 5. return from function: 1
tree value to find: 4. return from function: 0     ← o "-1" nunca existe, dá 0

print array const:           ← VAZIO, está correto
array const has value 1? 0

[set] before inserting duplicates:
5 3 9 1                      ← o 3 duplicado NÃO entrou: o set filtrou
[set] after attempting to insert duplicate:
5 3 9 1                      ← não mudou
[set] after insert(int*, int) with possible duplicates:
5 3 9 1 2 30 40              ← o 1 do array não repetiu, 2/30/40 entraram
```

**O teste que prova tudo:** rode com um valor repetido nos argumentos
(`./polyset 5 3 9 3 1`). O `print tree`/`print array` **deve** mostrar o repetido
(bags aceitam duplicatas), e o `[set]` **não deve** (sets não aceitam). Se os dois
comportamentos aparecerem, sua parte 1 e sua parte 2 estão certas.

Vazamento:
```bash
valgrind -q --leak-check=full ./polyset 5 3 9
```
Silêncio = limpo (confirmado).
