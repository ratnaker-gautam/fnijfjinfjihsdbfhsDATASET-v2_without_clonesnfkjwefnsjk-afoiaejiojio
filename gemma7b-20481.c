//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_AUTHOR_LENGTH 20

typedef struct Book {
    char title[MAX_BOOKS];
    char author[MAX_AUTHOR_LENGTH];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    int i = 0;
    for (; books[i].title[0] != '\0'; i++) {}
    strcpy(books[i].title, book.title);
    strcpy(books[i].author, book.author);
    books[i].quantity = book.quantity;
    i++;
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
    Book book1 = {"The Lord of the Flies", "William Golding", 10};
    addBook(book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 5};
    addBook(book2);

    searchBook("The Lord of the Flies");

    searchBook("The Great Gatsby");

    return 0;
}