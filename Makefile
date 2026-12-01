CC = clang
CFLAGS = -Wall -Wextra -ggdb -fsanitize=address

run: main
	./main program

check: main
	valgrind ./main program

main: main.c arena.c lexer.c parser.c
	${CC} ${CFLAGS} -o $@ $^

clean:
	rm -f main

.PHONY: clean
