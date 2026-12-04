CC=gcc
SRC = $(wildcard src/C/*.c)
LDLIBS = -lm
CFLAGS = -I include
example/qubit:
	$(CC) $(CFLAGS) $(SRC) examples/C/01_qubit.c -o 1.o $(LDLIBS)
	./1.o