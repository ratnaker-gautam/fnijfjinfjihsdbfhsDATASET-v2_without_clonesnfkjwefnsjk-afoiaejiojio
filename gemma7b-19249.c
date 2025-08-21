//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: paranoid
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

void initBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        books[i].quantity = 0;
    }
}

void addBook(char* title, char* author, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity += quantity;
            return;
        }
    }

    Book newBook;
    strcpy(newBook.title, title);
    strcpy(newBook.author, author);
    newBook.quantity = quantity;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            memcpy(&books[i], &newBook, sizeof(Book));
            return;
        }
    }

    printf("Error: No space for new book.\n");
}

int main() {
    initBooks();

    addBook("The Lord of the Flies", "William Golding", 10);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 5);
    addBook("To Kill a Mockingbird", "Harper Lee", 7);

    for (int i = 0; i < MAX_BOOKS; i++) {
        printf("%s by %s, quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
    }

    return 0;
}