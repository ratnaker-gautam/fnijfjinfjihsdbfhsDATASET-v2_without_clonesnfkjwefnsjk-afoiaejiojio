//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: all-encompassing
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
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            break;
        }
    }
    books[i].quantity++;
}

void searchBook(char *title) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Genre: %s\n", books[i].genre);
            printf("Quantity: %d\n", books[i].quantity);
            break;
        }
    }
    if (i == MAX_BOOKS) {
        printf("Book not found.\n");
    }
}

void updateBookQuantity(char *title, int quantity) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            break;
        }
    }
    if (i == MAX_BOOKS) {
        printf("Book not found.\n");
    }
}

void removeBook(char *title) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity--;
            if (books[i].quantity == 0) {
                books[i].quantity = 0;
            }
            break;
        }
    }
    if (i == MAX_BOOKS) {
        printf("Book not found.\n");
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", "Fiction", 5};
    addBook(book1);

    Book book2 = {"To Kill a Mockingbird", "Harper Lee", "Fiction", 10};
    addBook(book2);

    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", "Fiction", 7};
    addBook(book3);

    searchBook("The Lord of the Flies");

    updateBookQuantity("To Kill a Mockingbird", 15);

    removeBook("The Great Gatsby");

    searchBook("To Kill a Mockingbird");

    return 0;
}