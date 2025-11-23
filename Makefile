.PHONY: all test clean

all:
	gcc main.c calculate.c decode.c -o cmdcalc

test: all
	./cmdcalc 41 + 33 111 - 8 22 \* 5 221 % 111 100 + 13 -k 2

clean:
	rm -f cmdcalc
