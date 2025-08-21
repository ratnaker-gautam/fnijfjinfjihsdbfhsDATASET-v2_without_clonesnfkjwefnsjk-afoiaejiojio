//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    char genre[50];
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
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Genre: %s\n", books[i].genre);
            printf("Quantity: %d\n", books[i].quantity);
            break;
        }
    }
    if (books[i].title[0] == '\0') {
        printf("Book not found.\n");
    }
}

void updateBookQuantity(char *title, int quantity) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            break;
        }
    }
    if (books[i].title[0] == '\0') {
        printf("Book not found.\n");
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", "Fiction", 10};
    addBook(book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", "Fiction", 5};
    addBook(book2);

    Book book3 = {"To Kill a Mockingbird", "Harper Lee", "Fiction", 20};
    addBook(book3);

    searchBook("The Lord of the Flies");

    updateBookQuantity("The Great Gatsby", 12);

    searchBook("The Great Gatsby");

    return 0;
}