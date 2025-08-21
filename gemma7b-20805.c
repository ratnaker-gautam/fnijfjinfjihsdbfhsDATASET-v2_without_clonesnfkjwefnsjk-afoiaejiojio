//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100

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

    printf("Error: No space for new book.\n");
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

void listBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity > 0) {
            printf("%s by %s (Quantity: %d)\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 10};
    addBook(book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 5};
    addBook(book2);

    Book book3 = {"The Hobbit", "J.R.R. Tolkien", 20};
    addBook(book3);

    listBooks();

    removeBook("The Lord of the Flies");

    listBooks();

    return 0;
}