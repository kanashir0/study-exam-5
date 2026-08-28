#!/bin/bash
# Uso: ./test.sh            -> compila life/practice/life.c e roda os testes
# Uso: ./test.sh --valgrind -> roda tambem o teste de vazamento

cd "$(dirname "$0")" || exit 1

SRC=practice/life.c
BIN=/tmp/life_test

echo "=== compilando $SRC ==="
cc -Wall -Werror -Wextra "$SRC" -o "$BIN" || { echo "FALHA NA COMPILACAO"; exit 1; }
echo "ok"
echo

pass=0
fail=0

run_test() {
	local input="$1"; shift
	local expected="$1"; shift
	local got
	got=$(echo -n "$input" | "$BIN" "$@" | cat -e)
	if [ "$got" == "$expected" ]; then
		echo "OK    ./life $* <<< '$input'"
		pass=$((pass + 1))
	else
		echo "KO    ./life $* <<< '$input'"
		echo "--- esperado ---"
		echo "$expected"
		echo "--- obtido ---"
		echo "$got"
		echo "----------------"
		fail=$((fail + 1))
	fi
}

run_test 'sdxddssaaww' '     $
 000 $
 0 0 $
 000 $
     $' 5 5 0

run_test 'dxss' ' 0 $
 0 $
 0 $' 3 3 0

run_test 'dxss' '   $
000$
   $' 3 3 1

run_test 'dxss' ' 0 $
 0 $
 0 $' 3 3 2

echo
echo "passou: $pass    falhou: $fail"

if [ "$1" == "--valgrind" ]; then
	echo
	echo "=== valgrind (silencio = sem vazamento) ==="
	echo -n 'dxss' | valgrind -q --leak-check=full "$BIN" 3 3 5 > /dev/null
fi
