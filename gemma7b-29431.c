//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            return;
        }
    }

    printf("Error: Library is full.\n");
}

void removeBook(char title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity--;
            return;
        }
    }

    printf("Error: Book not found.\n");
}

void searchBook(char author) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].author, author) == 0) {
            printf("%s by %s, quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
        }
    }

    printf("No books found.\n");
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 5};
    Book book2 = {"To Kill a Mockingbird", "Harper Lee", 3};
    Book book3 = {"The Great Gatsby", "F. Scott Fitzgerald", 2};

    addBook(book1);
    addBook(book2);
    addBook(book3);

    searchBook("William Golding");
    removeBook("To Kill a Mockingbird");
    searchBook("William Golding");

    return 0;
}