CC=gcc
SRC = $(wildcard src/*.c)
LDLIBS = -lm
CFLAGS = -I include -Wall -Wextra
example/qubit:
	$(CC) $(CFLAGS) $(SRC) examples/C/01_qubit.c -o 1.o $(LDLIBS)
	./1.o
example/statevector:
	$(CC) $(CFLAGS) $(SRC) examples/C/02_statevector.c -o 2.o $(LDLIBS)
	./2.o
example/matrix:
	$(CC) $(CFLAGS) $(SRC) examples/C/03_matrix.c -o 3.o $(LDLIBS)
	./3.o
example/gates:
	$(CC) $(CFLAGS) $(SRC) examples/C/04_gates.c -o 4.o $(LDLIBS)
	./4.o
example/probability:
	$(CC) $(CFLAGS) $(SRC) examples/C/05_probability.c -o 5.o $(LDLIBS)
	./5.o
example/measure:
	$(CC) $(CFLAGS) $(SRC) examples/C/06_measurements.c -o 6.o $(LDLIBS)
	./6.o
example/algorithms:
	$(CC) $(CFLAGS) $(SRC) examples/C/06_algorithm.c -o 7.o $(LDLIBS)
	./7.o
python:
	python -m pip install -e .

build:
	python -m build
clean:
	rm -f *.o
	rm -f *.so
	rm -f *.pyd
	rm -rf build dist *.egg-info
	find . -type d -name "__pycache__" -exec rm -rf {} +
	find . -type f \( -name "*.so" -o -name "*.pyd" \) -delete