//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[20];
    char author[20];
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

void removeBook(char title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity--;
            return;
        }
    }

    printf("Error: Book not found!\n");
}

void searchBook(char title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            return;
        }
    }

    printf("Error: Book not found!\n");
}

int main() {
    Book book1 = {"Romeo and Juliet", "William Shakespeare", 5};
    Book book2 = {"The Merchant of Venice", "William Shakespeare", 3};
    Book book3 = {"Otello", "William Shakespeare", 2};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("Romeo and Juliet");
    removeBook("The Merchant of Venice");

    searchBook("Romeo and Juliet");
    searchBook("Otello");

    return 0;
}