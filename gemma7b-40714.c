//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

struct book {
    char title[50];
    char author[50];
    int quantity;
    int available;
};

struct book books[MAX_BOOKS];

void addBook(char *title, char *author, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].available == 0) {
            strcpy(books[i].title, title);
            strcpy(books[i].author, author);
            books[i].quantity = quantity;
            books[i].available = 1;
            return;
        }
    }

    printf("Error: Library is full!");
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            printf("Available: %d\n", books[i].available);
            return;
        }
    }

    printf("Book not found!");
}

int main() {
    addBook("The Lord of the Flies", "William Golding", 5);
    addBook("To Kill a Mockingbird", "Harper Lee", 10);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 7);

    searchBook("The Lord of the Flies");

    return 0;
}