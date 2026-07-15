CC = clang
CFLAGS = -Wall -Wextra

run: main
	./main program

check: main
	valgrind ./main program

main: main.c utils.h
	${CC} ${CFLAGS} -o main main.c

clean:
	rm -f main

.PHONY: clean
