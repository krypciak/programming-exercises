#!/bin/bash
comp() {
	clear
	echo compiling...
	g++ a.cpp -o a.e -std=c++23 -g -DTEST -Wall -Wextra && echo ------ && ./a.e && echo .
}
export -f comp
ls a.cpp | entr -r sh -c comp
