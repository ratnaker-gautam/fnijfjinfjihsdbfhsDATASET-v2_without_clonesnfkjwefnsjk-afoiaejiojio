//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct book {
    char title[50];
    char author[50];
    int quantity;
    int id;
};

struct library {
    struct book books[MAX_BOOKS];
    int numBooks;
};

void addBook(struct library *lib, char *title, char *author, int quantity) {
    lib->numBooks++;
    strcpy(lib->books[lib->numBooks - 1].title, title);
    strcpy(lib->books[lib->numBooks - 1].author, author);
    lib->books[lib->numBooks - 1].quantity = quantity;
    lib->books[lib->numBooks - 1].id = lib->numBooks - 1;
}

void searchBook(struct library *lib, char *title) {
    for (int i = 0; i < lib->numBooks; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            printf("Title: %s\n", lib->books[i].title);
            printf("Author: %s\n", lib->books[i].author);
            printf("Quantity: %d\n", lib->books[i].quantity);
            printf("ID: %d\n", lib->books[i].id);
            return;
        }
    }

    printf("Book not found.\n");
}

int main() {
    struct library lib;
    lib.numBooks = 0;

    addBook(&lib, "The Lord of the Flies", "William Golding", 5);
    addBook(&lib, "The Great Gatsby", "F. Scott Fitzgerald", 10);
    addBook(&lib, "To Kill a Mockingbird", "Harper Lee", 7);

    searchBook(&lib, "The Great Gatsby");

    return 0;
}