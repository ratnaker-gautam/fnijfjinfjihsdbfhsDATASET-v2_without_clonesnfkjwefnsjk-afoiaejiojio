//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {}
    books[i] = book;
}

void searchBook(char *title) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book: %s, Author: %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

void updateBookQuantity(char *title, int quantity) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
        }
    }
}

void removeBook(char *title) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].title[0] = '\0';
        }
    }
}

int main() {
    Book book1 = {"Blade Runner", "Philip K. Dick", 5};
    addBook(book1);

    Book book2 = {"The Matrix Reloaded", "The Wachowskis", 3};
    addBook(book2);

    searchBook("Blade Runner");
    updateBookQuantity("Blade Runner", 10);
    removeBook("The Matrix Reloaded");
    searchBook("Blade Runner");

    return 0;
}