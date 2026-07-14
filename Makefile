CC = clang
CFLAGS = -Wall -Wextra

run: main
	./main program

main: main.c
	${CC} ${CFLAGS} -o main main.c

clean:
	rm main

.PHONY: clean
