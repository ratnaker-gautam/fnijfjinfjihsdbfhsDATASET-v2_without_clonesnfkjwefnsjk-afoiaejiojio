//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_AUTHOR 20

typedef struct Book {
    char title[50];
    char author[MAX_AUTHOR];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {
        if (strcmp(book.title, books[i].title) == 0) {
            books[i].quantity++;
            return;
        }
    }

    books[i] = book;
}

void searchBook(char *title) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {
        if (strcmp(title, books[i].title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 10};
    addBook(book1);

    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 8};
    addBook(book2);

    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 6};
    addBook(book3);

    searchBook("The Lord of the Flies");

    searchBook("To Kill a Mockingbird");

    searchBook("The Great Gatsby");

    return 0;
}