CC = cc
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic

lab3: main.o input.o stack.o sorts.o
	$(CC) $(CFLAGS) -o $@ $^

benchmark: benchmark.o input.o stack.o sorts.o
	$(CC) $(CFLAGS) -o $@ $^

main.o input.o benchmark.o: input.h
main.o input.o stack.o sorts.o benchmark.o: stack.h
