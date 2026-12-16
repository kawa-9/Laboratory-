CC = clang
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
CPPFLAGS = -Istack -Imenu
OBJECTS = main.o menu/menu.o stack/stack.o io/input.o io/output.o sorts/insertion.o sorts/merge.o benchmarking/benchmark.o

all: lab3

lab3: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

main.o menu/menu.o: menu/menu.h

%.o: %.c stack/stack.h
	$(CC) $(CPPFLAGS) $(CFLAGS) -c $< -o $@

run: lab3
	./lab3

clean:
	rm -f $(OBJECTS) lab3

.PHONY: all run clean
