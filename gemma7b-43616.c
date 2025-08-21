//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: futuristic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOKS 100

struct Book {
    char title[50];
    char author[50];
    int quantity;
    double price;
};

struct Library {
    struct Book books[MAX_BOOKS];
    int numBooks;
    char name[50];
};

void addBook(struct Library *lib, char *title, char *author, int quantity, double price) {
    lib->numBooks++;
    strcpy(lib->books[lib->numBooks - 1].title, title);
    strcpy(lib->books[lib->numBooks - 1].author, author);
    lib->books[lib->numBooks - 1].quantity = quantity;
    lib->books[lib->numBooks - 1].price = price;
}

void searchBook(struct Library *lib, char *title) {
    int i = 0;
    for (i = 0; i < lib->numBooks; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            printf("Title: %s\n", lib->books[i].title);
            printf("Author: %s\n", lib->books[i].author);
            printf("Quantity: %d\n", lib->books[i].quantity);
            printf("Price: %.2lf\n", lib->books[i].price);
            break;
        }
    }

    if (i == lib->numBooks) {
        printf("Book not found.\n");
    }
}

int main() {
    struct Library lib;
    lib.numBooks = 0;
    strcpy(lib.name, "Future Library");

    addBook(&lib, "The Martian Chronicles", "Ray Bradbury", 50, 10.0);
    addBook(&lib, "The Lord of the Flies", "William Golding", 20, 12.0);
    addBook(&lib, "To Kill a Mockingbird", "Harper Lee", 30, 14.0);

    searchBook(&lib, "The Martian Chronicles");

    return 0;
}