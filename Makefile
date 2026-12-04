all: bookshop

bookshop: main.o book.o
	gcc -o bookshop main.o book.o

main.o: main.c book.h
	gcc -c main.c

book.o: book.c book.h
	gcc -c book.c

clean:
	rm -f main.o book.o bookshop
