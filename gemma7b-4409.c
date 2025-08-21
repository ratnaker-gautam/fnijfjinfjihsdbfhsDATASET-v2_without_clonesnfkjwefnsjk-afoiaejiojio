//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct Book {
    char title[50];
    char author[50];
    int quantity;
    float price;
};

struct Book books[MAX_BOOKS];

void addBook(struct Book book) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {
        if (strcmp(book.title, books[i].title) == 0) {
            books[i].quantity++;
            return;
        }
    }

    books[i] = book;
}

void searchBook(char *title) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {
        if (strcmp(title, books[i].title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            printf("Price: %.2f\n", books[i].price);
            return;
        }
    }

    printf("Book not found.\n");
}

void updateBook(char *title, int quantity) {
    int i = 0;
    for (i = 0; books[i].title[0] != '\0'; i++) {
        if (strcmp(title, books[i].title) == 0) {
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    struct Book book1 = {"The Lord of the Flies", "William Golding", 10, 10.0};
    struct Book book2 = {"To Kill a Mockingbird", "Harper Lee", 8, 12.0};
    struct Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 6, 15.0};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("The Lord of the Flies");
    updateBook("To Kill a Mockingbird", 12);

    searchBook("To Kill a Mockingbird");

    return 0;
}