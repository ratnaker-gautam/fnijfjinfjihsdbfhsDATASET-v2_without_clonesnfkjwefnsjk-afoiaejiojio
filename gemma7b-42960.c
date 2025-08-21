//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: surprised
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
    int i = 0;
    for (; i < MAX_BOOKS && books[i].title[0] != '\0'; i++) {}
    books[i] = book;
}

void searchBook(char *title) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Title: %s\n", books[i].title);
            printf("Author: %s\n", books[i].author);
            printf("Quantity: %d\n", books[i].quantity);
            break;
        }
    }
    if (books[i].title[0] == '\0') {
        printf("Book not found.\n");
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 50};
    addBook(book1);

    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 20};
    addBook(book2);

    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 30};
    addBook(book3);

    searchBook("The Lord of the Flies");

    searchBook("To Kill a Mockingbird");

    searchBook("The Great Gatsby");

    return 0;
}