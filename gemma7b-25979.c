//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[256];
    char author[256];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(char *title, char *author, int quantity) {
    Book newBook;
    strcpy(newBook.title, title);
    strcpy(newBook.author, author);
    newBook.quantity = quantity;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = newBook;
            return;
        }
    }

    printf("Error: No space for new book.\n");
}

void removeBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = 0;
            printf("Book %s removed.\n", title);
            return;
        }
    }

    printf("Book not found.\n");
}

void listBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity > 0) {
            printf("Book: %s, Author: %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

int main() {
    addBook("The Lord of the Flies", "William Golding", 5);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 3);
    addBook("The Catcher in the Rye", "J.D. Salinger", 2);

    listBooks();

    removeBook("The Great Gatsby");

    listBooks();

    return 0;
}