#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "book.h"

void addbook(booklist* list, int id, char* title, char* author, float price, int year) {
	book* new = (book*)calloc(1, sizeof(book));
	new->id = id;
	strcpy(new->title, title);
	strcpy(new->author, author);
	new->price = price;
	new->year = year;
	new->next = NULL;

	if (list->first == NULL) {
		list->first = new;
		list->last = new;
	} else {
		list->last->next = new;
		list->last = new;
	}
	list->n++;
}

book* getbook(booklist* list, int index) {
	if (index < 0 || index >= list->n)
		return NULL;
	book* current = list->first;
	for (int i = 0; i < index; i++)
		current = current->next;
	return current;
}

void delbook(booklist* list, int index) {
	if (list->first == NULL)
		return;
	if (index < 0 || index >= list->n)
		return;

	if (index == 0) {
		book* temp = list->first;
		list->first = temp->next;
		if (list->first == NULL)
			list->last = NULL;
		free(temp);
		list->n--;
		return;
	}

	book* prev = getbook(list, index - 1);
	book* current = prev->next;
	prev->next = current->next;
	if (current == list->last)
		list->last = prev;
	free(current);
	list->n--;
}

void printbook(booklist* list) {
	if (list->first == NULL) {
		printf("Список пустой\n");
		return;
	}
	book* current = list->first;
	int i = 1;
	while (current != NULL) {
		printf("%d) id =%d %s | Автор: %s | Цена: %.2f | Год издания: %d\n", i, current->id, current->title, current->author, current->price, current->year);
		current = current->next;
		i++;
	}
}

void freebook(booklist* list) {
	book* current = list->first;
	while (current != NULL) {
		book* temp = current->next;
		free(current);
		current = temp;
	}
	list->first = NULL;
	list->last = NULL;
	list->n = 0;
}

void searchbook(booklist* list) {
	char author[100];
	float mxprice;
	printf("Автор: ");
	scanf("%s", author);
	printf("Максимальная цена: ");
	scanf("%f", &mxprice);

	book* current = list->first;
	int found = 0;
	while (current != NULL) {
		if (strstr(current->author, author) != NULL && current->price <= mxprice) {
			printf("id=%d %s | %s | %.2f | %d\n", current->id, current->title, current->author, current->price, current->year);
			found = 1;
		}
		current = current->next;
	}
	if (found == 0)
		printf("Не найдено\n");
}

void editbook(booklist* list) {
	int index;
	printf("Номер: ");
	scanf("%d", &index);

	book* b = getbook(list, index - 1);
	if (b == NULL) {
		printf("Нет такой книги\n");
		return;
	}
	printf("Новое название: ");
	scanf("%s", b->title);
	printf("Новый автор: ");
	scanf("%s", b->author);
	printf("Новая цена: ");
	scanf("%f", &b->price);
	printf("Новый год издания: ");
	scanf("%d", &b->year);
}

void loadbook(booklist* list, char* filename) {
	FILE* f = fopen(filename, "r");
	if (f == NULL)
		return;

	int id;
	int year;
	float price;
	char title[100];
	char author[100];
	while (fscanf(f, "%d %s %s %f %d", &id, title, author, &price, &year) == 5) {
		addbook(list, id, title, author, price, year);
	}
	fclose(f);
}

void savebook(booklist* list, char* filename) {
	FILE* f = fopen(filename, "w");
	if (f == NULL)
		return;

	book* current = list->first;
	while (current != NULL) {
		fprintf(f, "id: %d) Название: %s | Автор: %s | Цена: %.2f | Год издания: %d\n", current->id, current->title, current->author, current->price, current->year);
		current = current->next;
	}
	fclose(f);
}
