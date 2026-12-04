#ifndef BOOK_H
#define BOOK_H

typedef struct book {
	int id;
	char title[100];
	char author[100];
	float price;
	int year;
	struct book* next;
} book;
typedef struct booklist {
	book* first;
	book* last;
	int n;
} booklist;

void addbook(booklist* list, int id, char* title, char* author, float price, int year);
book* getbook(booklist* list, int index);
void delbook(booklist* list, int index);
void printbook(booklist* list);
void freebook(booklist* list);
void searchbook(booklist* list);
void editbook(booklist* list);
void loadbook(booklist* list, char* filename);
void savebook(booklist* list, char* filename);

#endif
