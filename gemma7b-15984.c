//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            break;
        }
    }
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book: %s, Author: %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
            break;
        }
    }
}

void updateBookQuantity(char *title, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            break;
        }
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 10};
    addBook(book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 5};
    addBook(book2);

    Book book3 = {"To Kill a Mockingbird", "Harper Lee", 7};
    addBook(book3);

    searchBook("The Lord of the Flies");
    updateBookQuantity("The Great Gatsby", 12);
    searchBook("The Great Gatsby");

    return 0;
}