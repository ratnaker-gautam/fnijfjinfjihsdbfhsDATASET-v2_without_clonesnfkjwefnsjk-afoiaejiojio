//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void insertBook(Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            return;
        }
    }

    printf("Error: Library is full!");
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book: %s, Author: %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
            return;
        }
    }

    printf("Book not found!");
}

void updateBookQuantity(char *title, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Book not found!");
}

void deleteBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = 0;
            return;
        }
    }

    printf("Book not found!");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 5};
    insertBook(book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 3};
    insertBook(book2);

    searchBook("The Lord of the Flies");
    updateBookQuantity("The Great Gatsby", 7);
    deleteBook("The Great Gatsby");

    searchBook("The Great Gatsby");

    return 0;
}