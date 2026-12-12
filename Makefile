CC = clang
CFLAGS = -std=c11 -O2 -Wall -Wextra -Wpedantic
OBJECTS = main.o stack.o input.o output.o sorts.o benchmark.o

all: lab3.exe

lab3.exe: $(OBJECTS)
	$(CC) $(CFLAGS) $(OBJECTS) -o $@

%.o: %.c stack.h
	$(CC) $(CFLAGS) -c $< -o $@

run: lab3.exe
	./lab3.exe

clean:
ifeq ($(OS),Windows_NT)
	-del /Q $(OBJECTS) lab3.exe
else
	rm -f $(OBJECTS) lab3.exe
endif

.PHONY: all run clean
