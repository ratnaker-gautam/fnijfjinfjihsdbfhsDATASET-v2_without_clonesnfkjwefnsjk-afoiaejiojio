//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Ken Thompson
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
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            return;
        }
    }

    printf("Error: No space for book.\n");
}

void searchBook(char *title) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book: %s, Author: %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 5};
    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 10};
    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 7};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("The Lord of the Flies");
    searchBook("To Kill a Mockingbird");

    return 0;
}