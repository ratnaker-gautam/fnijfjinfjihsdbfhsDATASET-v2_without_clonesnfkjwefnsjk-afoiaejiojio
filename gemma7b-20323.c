//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOKS 100

struct Book {
    char title[50];
    char author[50];
    int quantity;
    int id;
};

struct Book Library[MAX_BOOKS];

void addBook(struct Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (Library[i].id == 0) {
            Library[i] = book;
            return;
        }
    }

    printf("Error: Library is full.\n");
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(Library[i].title, title) == 0) {
            printf("Title: %s\n", Library[i].title);
            printf("Author: %s\n", Library[i].author);
            printf("Quantity: %d\n", Library[i].quantity);
            printf("ID: %d\n", Library[i].id);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    struct Book book1 = {"The Lord of the Flies", "William Golding", 50, 1};
    struct Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 20, 2};
    struct Book book3 = {"The Hobbit", "J.R.R. Tolkien", 30, 3};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("The Lord of the Flies");

    return 0;
}