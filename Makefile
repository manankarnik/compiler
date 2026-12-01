CC = clang
CFLAGS = -Wall -Wextra -ggdb -fsanitize=address

run: main
	./main program

check: main
	valgrind ./main program

%.o: %.c
	${CC} ${CFLAGS} -c -o $@ $<

main: main.c arena.o lexer.o parser.o interpreter.o
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f main

.PHONY: clean
