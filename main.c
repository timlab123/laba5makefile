#include <stdio.h>
#include "book.h"

int main() {
	booklist list;
	list.first = NULL;
	list.last = NULL;
	list.n = 0;

	loadbook(&list, "books.txt");

	int choice = -1;
	while (choice != 0) {
		printf("\n1. Вывести\n");
                printf("2. Добавить\n");
                printf("3. Удалить\n");
                printf("4. Редактировать\n");
                printf("5. Поиск\n");
                printf("6. Сохранить\n");
                printf("0. Выход\n");
		printf("Номер: ");
		scanf("%d", &choice);

		if (choice == 1) {
			printbook(&list);
		} else if (choice == 2) {
			int id, year;
			float price;
			char title[100], author[100];
			printf("id: ");
			scanf("%d", &id);
			printf("Название: ");
			scanf("%s", title);
			printf("Автор: ");
			scanf("%s", author);
			printf("Цена: ");
			scanf("%f", &price);
			printf("Год: ");
			scanf("%d", &year);
			addbook(&list, id, title, author, price, year);
		} else if (choice == 3) {
			int index;
			printf("Номер: ");
			scanf("%d", &index);
			delbook(&list, index - 1);
		} else if (choice == 4) {
			editbook(&list);
		} else if (choice == 5) {
			searchbook(&list);
		} else if (choice == 6) {
			savebook(&list, "books.txt");
			printf("Сохранено\n");
		}
	}

	freebook(&list);
	return 0;
}
