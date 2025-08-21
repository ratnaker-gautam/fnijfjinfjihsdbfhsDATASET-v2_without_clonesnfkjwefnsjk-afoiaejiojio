//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 50
#define MAX_GENRE_LEN 20

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char genre[MAX_GENRE_LEN];
    char content[1000000];
} book_t;

int num_books = 0;
book_t books[MAX_BOOKS];

void add_book() {
    if (num_books >= MAX_BOOKS) {
        printf("Sorry, cannot add more books.\n");
        return;
    }

    book_t book;
    printf("Enter book title: ");
    scanf("%s", book.title);

    printf("Enter book author: ");
    scanf("%s", book.author);

    printf("Enter book genre: ");
    scanf("%s", book.genre);

    printf("Enter book content: ");
    fgets(book.content, sizeof(book.content), stdin);

    strcat(book.content, "\n");
    books[num_books++] = book;

    printf("Book added successfully!\n");
}

void read_book(int index) {
    if (index >= num_books || index < 0) {
        printf("Invalid book index.\n");
        return;
    }

    book_t book = books[index];
    printf("Book Title: %s\n", book.title);
    printf("Book Author: %s\n", book.author);
    printf("Book Genre: %s\n", book.genre);
    printf("Book Content:\n%s", book.content);
}

int main() {
    char choice;
    while (1) {
        printf("\nEbook Reader\n");
        printf("1. Add book\n2. Read book\n3. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
        case '1':
            add_book();
            break;
        case '2':
            printf("Enter book index: ");
            int index;
            scanf("%d", &index);
            read_book(index);
            break;
        case '3':
            exit(0);
        default:
            printf("Invalid choice.\n");
            break;
        }
    }

    return 0;
}