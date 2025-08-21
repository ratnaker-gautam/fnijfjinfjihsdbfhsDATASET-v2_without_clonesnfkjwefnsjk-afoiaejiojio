//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Sherlock Holmes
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

void initializeBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        books[i].quantity = 0;
    }
}

void addBook(char* title, char* author, char* genre, int quantity) {
    Book newBook;
    strcpy(newBook.title, title);
    strcpy(newBook.author, author);
    strcpy(newBook.genre, genre);
    newBook.quantity = quantity;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, newBook.title);
            strcpy(books[i].author, newBook.author);
            strcpy(books[i].genre, newBook.genre);
            books[i].quantity = newBook.quantity;
            return;
        }
    }

    printf("Error: The library is full.");
}

void searchBooks(char* title, char* author) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0 && strcmp(books[i].author, author) == 0) {
            printf("Book Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Genre: %s\n", books[i].genre);
            printf("Quantity: %d\n", books[i].quantity);
            printf("\n");
        }
    }
}

int main() {
    initializeBooks();

    addBook("The Lord of the Flies", "William Golding", "Coming-of-age", 5);
    addBook("To Kill a Mockingbird", "Harper Lee", "Classic", 10);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", "Jazz", 7);

    searchBooks("To Kill a Mockingbird", "Harper Lee");

    return 0;
}