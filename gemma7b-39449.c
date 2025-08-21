//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: imaginative
#include <stdio.h>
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
    printf("Error: Library is full!\n");
}

void searchBook(char *title) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            printf("Book: %s by %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
            return;
        }
    }
    printf("Book not found.\n");
}

void updateBookQuantity(char *title, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            books[i].quantity = quantity;
            return;
        }
    }
    printf("Book not found.\n");
}

void listBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity > 0) {
            printf("Book: %s by %s, Quantity: %d\n", books[i].title, books[i].author, books[i].quantity);
        }
    }
}

int main() {
    Book book1 = {"The Lord of the Flies", "William Golding", 10};
    addBook(book1);

    Book book2 = {"The Great Gatsby", "F. Scott Fitzgerald", 5};
    addBook(book2);

    searchBook("The Lord of the Flies");
    updateBookQuantity("The Lord of the Flies", 15);
    listBooks();

    return 0;
}