//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: secure
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[255];
    char author[255];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            return;
        }
    }

    printf("Error: Library is full.\n");
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book: %s, Author: %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
            return;
        }
    }

    printf("Book not found.\n");
}

void updateBookQuantity(char *title, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 10};
    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 20};
    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 15};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("The Lord of the Flies");
    updateBookQuantity("To Kill a Mockingbird", 25);

    searchBook("To Kill a Mockingbird");

    return 0;
}