main.o: main.c
	gcc -c main.c
queue.o: queue.c
	gcc -c queue.c
all: main.o queue.o
	gcc -O3 main.o queue.o -o queue
run: all
	./queue
