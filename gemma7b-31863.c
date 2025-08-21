//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: post-apocalyptic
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
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            break;
        }
    }
}

void searchBooks(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Genre: %s\n", books[i].genre);
            printf("Quantity: %d\n", books[i].quantity);
            printf("\n");
        }
    }
}

void main() {
    Book book1 = {"The Road", "Cormac McCarthy", "Post-apocalyptic", 5};
    addBook(book1);

    Book book2 = {"The Waste Land", "T.S. Eliot", "Modernism", 2};
    addBook(book2);

    Book book3 = {"The Book Thief", "Markus Zusak", "Coming-of-age", 3};
    addBook(book3);

    searchBooks("The Road");
    searchBooks("The Waste Land");
    searchBooks("The Book Thief");
}