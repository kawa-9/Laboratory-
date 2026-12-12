CC = clang
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
OBJECTS = main.o stack.o input.o output.o sorts.o benchmark.o

all: lab3

lab3: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

%.o: %.c stack.h
	$(CC) $(CFLAGS) -c $< -o $@

run: lab3
	./lab3

clean:
	rm -f $(OBJECTS) lab3

.PHONY: all run clean
