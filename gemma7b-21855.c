//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
    char libraryName[50];
};

void initializeLibrary(struct Library *lib) {
    lib->numBooks = 0;
    lib->libraryName[0] = '\0';
}

void addBook(struct Library *lib, struct Book book) {
    lib->books[lib->numBooks++] = book;
}

void searchBook(struct Library *lib, char *title) {
    for (int i = 0; i < lib->numBooks; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            printf("Book found: %s by %s, quantity: %d, price: %.2lf\n", lib->books[i].title, lib->books[i].author, lib->books[i].quantity, lib->books[i].price);
        }
    }
}

int main() {
    struct Library lib;
    initializeLibrary(&lib);

    struct Book book1 = {"The Lord of the Flies", "William Golding", 10, 15.0};
    struct Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 8, 20.0};
    struct Book book3 = {"The Hobbit", "J.R.R. Tolkien", 12, 12.0};

    addBook(&lib, book1);
    addBook(&lib, book2);
    addBook(&lib, book3);

    searchBook(&lib, "The Lord of the Flies");

    return 0;
}