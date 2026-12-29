#!/bin/bash
ulimit -s 16777216
comp() {
	clear
	echo compiling...
	g++ a.cpp -o a.e -std=c++23 -DTEST -g -Wall -Wextra && echo ------ && ./a.e && echo .
}
export -f comp
ls a.cpp | entr -r sh -c comp
