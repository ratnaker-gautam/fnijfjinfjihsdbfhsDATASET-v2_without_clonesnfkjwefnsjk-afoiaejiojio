//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: minimalist
#include <stdio.h>
#include <string.h>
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

void listBooks() {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        printf("%s by %s (Qty: %d)\n", books[i].title, books[i].author, books[i].quantity);
    }
}

void searchBooks(char *title) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("%s by %s (Qty: %d)\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 50};
    addBook(book1);

    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 20};
    addBook(book2);

    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 10};
    addBook(book3);

    listBooks();

    searchBooks("The Lord of the Flies");

    return 0;
}