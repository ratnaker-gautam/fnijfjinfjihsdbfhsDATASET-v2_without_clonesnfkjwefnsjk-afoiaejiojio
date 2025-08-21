//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_CHAR 255

typedef struct Book {
    char title[MAX_CHAR];
    char author[MAX_CHAR];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void displayBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity > 0) {
            printf("%s by %s (Quantity: %d)\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

void addBook(char *title, char *author, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, title);
            strcpy(books[i].author, author);
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Library is full!");
}

void updateBookQuantity(char *title, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Book not found!");
}

int main() {
    addBook("The Lord of the Flies", "William Golding", 5);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 3);
    addBook("Pride and Prejudice", "Jane Austen", 2);

    displayBooks();

    updateBookQuantity("The Lord of the Flies", 10);

    displayBooks();

    return 0;
}