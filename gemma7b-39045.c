//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: light-weight
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(char* title, char* author, int quantity) {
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

void searchBook(char* title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    addBook("The Lord of the Flies", "William Golding", 5);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 10);
    addBook("To Kill a Mockingbird", "Harper Lee", 7);

    searchBook("The Lord of the Flies");

    return 0;
}