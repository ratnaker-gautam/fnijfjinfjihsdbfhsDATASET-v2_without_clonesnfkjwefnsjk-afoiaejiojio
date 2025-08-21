//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 100

typedef struct book {
    char title[50];
    char author[50];
    char genre[50];
    int quantity;
} book;

book books[MAX];

void addBook(book book);
void removeBook(book book);
void searchBook(book book);

int main() {
    book book1 = {"Romeo and Juliet", "William Shakespeare", "Drama", 5};
    addBook(book1);

    book book2 = {"The Merchant of Venice", "William Shakespeare", "Comedy", 3};
    addBook(book2);

    book book3 = {"Otello", "William Shakespeare", "Tragedy", 2};
    addBook(book3);

    searchBook(book2);

    removeBook(book3);

    searchBook(book2);

    return 0;
}

void addBook(book book) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {}
    books[i] = book;
}

void removeBook(book book) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, book.title) == 0) {
            books[i] = books[i + 1];
            break;
        }
    }
}

void searchBook(book book) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, book.title) == 0) {
            printf("Book Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Genre: %s\n", books[i].genre);
            printf("Quantity: %d\n", books[i].quantity);
            break;
        }
    }
    if (i == MAX) {
        printf("Book not found.\n");
    }
}