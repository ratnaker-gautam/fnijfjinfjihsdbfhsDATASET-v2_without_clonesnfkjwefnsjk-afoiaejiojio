//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void initializeBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        books[i].quantity = 0;
    }
}

void addBook(char *title, char *author, int quantity) {
    Book newBook;
    strcpy(newBook.title, title);
    strcpy(newBook.author, author);
    newBook.quantity = quantity;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, newBook.title);
            strcpy(books[i].author, newBook.author);
            books[i].quantity = newBook.quantity;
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

int main() {
    initializeBooks();

    addBook("The Lord of the Flies", "William Golding", 5);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 3);
    addBook("To Kill a Mockingbird", "Harper Lee", 2);

    searchBook("The Lord of the Flies");

    return 0;
}