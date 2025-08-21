//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: curious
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

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 50};
    addBook(book1);

    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 30};
    addBook(book2);

    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 20};
    addBook(book3);

    searchBook("The Lord of the Flies");
    updateBookQuantity("To Kill a Mockingbird", 40);
    searchBook("To Kill a Mockingbird");

    return 0;
}