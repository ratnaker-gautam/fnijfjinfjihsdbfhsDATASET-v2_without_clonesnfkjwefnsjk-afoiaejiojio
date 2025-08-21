//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 1000
#define MAX_LINES 10000

typedef struct {
    char title[50];
    char author[50];
    int num_lines;
    char lines[MAX_LINES][100];
} book_t;

int num_books = 0;
book_t books[MAX_BOOKS];

void add_book() {
    if (num_books >= MAX_BOOKS) {
        printf("Cannot add more books.\n");
        return;
    }

    char title[50], author[50];
    printf("Enter book title: ");
    scanf("%s", title);
    printf("Enter book author: ");
    scanf("%s", author);

    int num_lines = 0;
    char line[100];
    while (fgets(line, 100, stdin)!= NULL) {
        strcat(line, "\n");
        strcpy(books[num_books].lines[num_lines++], line);
    }

    strcpy(books[num_books].title, title);
    strcpy(books[num_books].author, author);
    books[num_books].num_lines = num_lines;

    num_books++;
    printf("Book added successfully.\n");
}

void list_books() {
    printf("List of books:\n");
    for (int i = 0; i < num_books; i++) {
        printf("%d. %s by %s (%d lines)\n", i+1, books[i].title, books[i].author, books[i].num_lines);
    }
}

void read_book(int index) {
    if (index < 0 || index >= num_books) {
        printf("Invalid book index.\n");
        return;
    }

    printf("Reading book...\n");
    for (int i = 0; i < books[index].num_lines; i++) {
        printf("%s", books[index].lines[i]);
    }
}

int main() {
    while (1) {
        printf("1. Add book\n2. List books\n3. Read book\n4. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_book();
                break;
            case 2:
                list_books();
                break;
            case 3:
                int index;
                printf("Enter book index: ");
                scanf("%d", &index);
                read_book(index);
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}