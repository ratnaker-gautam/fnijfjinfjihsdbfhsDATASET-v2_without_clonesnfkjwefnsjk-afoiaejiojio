//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOKS 100

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

Book books[MAX_BOOKS];

void addBook(Book book) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, book.title);
            strcpy(books[i].author, book.author);
            books[i].quantity = book.quantity;
            return;
        }
    }

    printf("Error: No space for new book.\n");
}

void listBooks() {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity > 0) {
            printf("%s by %s (Q: %d)\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

void updateQuantity(Book book, int newQuantity) {
    int i = 0;
    for (i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, book.title) == 0 && strcmp(books[i].author, book.author) == 0) {
            books[i].quantity = newQuantity;
            return;
        }
    }

    printf("Error: Book not found.\n");
}

void main() {
    Book book1 = {"The Joy of Living", "Ken Thompson", 10};
    addBook(book1);

    Book book2 = {"The Art of Programming", "Robert C. Martin", 5};
    addBook(book2);

    listBooks();

    updateQuantity(book1, 15);

    listBooks();
}