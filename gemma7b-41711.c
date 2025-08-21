//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: grateful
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

    printf("Error: Library is full!\n");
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

    printf("Book not found!\n");
}

void updateQuantity(char *title, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Book not found!\n");
}

void printBooks() {
    printf("List of books:\n");
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity > 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            printf("\n");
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

    printBooks();

    searchBook("The Lord of the Flies");

    updateQuantity("To Kill a Mockingbird", 30);

    printBooks();

    return 0;
}