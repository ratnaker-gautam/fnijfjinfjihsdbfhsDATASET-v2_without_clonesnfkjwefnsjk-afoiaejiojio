//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
    char title[50];
    char author[50];
    int quantity;
    float price;
};

struct Library {
    struct Book books[MAX_BOOKS];
    int numBooks;
};

void addBook(struct Library *library) {
    library->numBooks++;
    strcpy(library->books[library->numBooks - 1].title, "Book Title");
    strcpy(library->books[library->numBooks - 1].author, "Author Name");
    library->books[library->numBooks - 1].quantity = 10;
    library->books[library->numBooks - 1].price = 20.0f;
}

void searchBook(struct Library *library, char *title) {
    for (int i = 0; i < library->numBooks; i++) {
        if (strcmp(library->books[i].title, title) == 0) {
            printf("Title: %s\n", library->books[i].title);
            printf("Author: %s\n", library->books[i].author);
            printf("Quantity: %d\n", library->books[i].quantity);
            printf("Price: %.2f\n", library->books[i].price);
            break;
        }
    }
}

int main() {
    struct Library library;
    library.numBooks = 0;

    addBook(&library);
    addBook(&library);
    addBook(&library);

    searchBook(&library, "Book Title");

    return 0;
}