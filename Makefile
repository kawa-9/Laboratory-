.PHONY: all run clean

all: lab3

lab3: main.o stack.o insertion_sort.o merge_sort.o stack_in_out.o benchmark.o
	clang main.o stack.o insertion_sort.o merge_sort.o stack_in_out.o benchmark.o -o lab3

main.o: main.c stack_in_out.h
	clang -c main.c -o main.o

stack.o: stack.c stack.h
	clang -c stack.c -o stack.o

insertion_sort.o: insertion_sort.c insertion_sort.h stack.h stack_in_out.h
	clang -c insertion_sort.c -o insertion_sort.o

merge_sort.o: merge_sort.c merge_sort.h stack.h stack_in_out.h
	clang -c merge_sort.c -o merge_sort.o

stack_in_out.o: stack_in_out.c stack_in_out.h stack.h insertion_sort.h merge_sort.h
	clang -c stack_in_out.c -o stack_in_out.o
benchmark.o: benchmark.c stack.h insertion_sort.h merge_sort.h
	clang -c benchmark.c -o benchmark.o

run: lab3
	./lab3

clean:
	rm -f main.o stack.o insertion_sort.o merge_sort.o stack_in_out.o benchmark.o lab3
