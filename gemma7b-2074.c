//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: minimalist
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
            return;
        }
    }

    printf("Error: Library is full!");
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Book not found!");
}

int main() {
    Book book1 = {"The Book Thief", "Marcus Zusak", 5};
    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 3};
    Book book3 = {"To Kill a Mockingbird", "Harper Lee", 2};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("The Book Thief");

    return 0;
}