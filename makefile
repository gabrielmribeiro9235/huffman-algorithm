CC = gcc
CFLAGS = -Wall -Wextra

.PHONY: all clean

all: main

main: huffman/huffman.o main.o
	$(CC) $(CFLAGS) -o main huffman/huffman.o main.o

main.o: main.c huffman/huffman.h
	$(CC) $(CFLAGS) -c -o main.o main.c

huffman/huffman.o: huffman/huffman.c huffman/huffman.h
	$(CC) $(CFLAGS) -c -o huffman/huffman.o huffman/huffman.c

clean:
	rm -f main main.o huffman/*.o