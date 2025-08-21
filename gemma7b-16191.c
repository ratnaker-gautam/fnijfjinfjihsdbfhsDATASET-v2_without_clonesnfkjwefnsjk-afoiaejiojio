//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: cheerful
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

struct Library {
    struct Book books[MAX_BOOKS];
    int numBooks;
};

void addBook(struct Library *lib, char *title, char *author, int quantity, float price) {
    lib->numBooks++;

    if (lib->numBooks > MAX_BOOKS) {
        printf("Error: Library is full!\n");
        return;
    }

    strcpy(lib->books[lib->numBooks - 1].title, title);
    strcpy(lib->books[lib->numBooks - 1].author, author);
    lib->books[lib->numBooks - 1].quantity = quantity;
    lib->books[lib->numBooks - 1].price = price;
}

void searchBook(struct Library *lib, char *title) {
    int i;

    for (i = 0; i < lib->numBooks; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            printf("Title: %s\n", lib->books[i].title);
            printf("Author: %s\n", lib->books[i].author);
            printf("Quantity: %d\n", lib->books[i].quantity);
            printf("Price: %.2f\n", lib->books[i].price);
            return;
        }
    }

    printf("Book not found!\n");
}

int main() {
    struct Library library;
    library.numBooks = 0;

    addBook(&library, "The Lord of the Flies", "William Golding", 5, 10.0);
    addBook(&library, "To Kill a Mockingbird", "Harper Lee", 3, 12.0);
    addBook(&library, "The Great Gatsby", "F. Scott Fitzgerald", 2, 15.0);

    searchBook(&library, "To Kill a Mockingbird");

    return 0;
}