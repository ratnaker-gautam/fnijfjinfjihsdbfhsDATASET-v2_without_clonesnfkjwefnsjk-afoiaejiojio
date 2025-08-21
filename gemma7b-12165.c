//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BORROWERS 50

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

typedef struct Borrower {
    char name[50];
    int books_borrowed;
    Book borrowed_books[MAX_BOOKS];
} Borrower;

Book books[MAX_BOOKS];
Borrower borrowers[MAX_BORROWERS];

void init_books() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        books[i].quantity = 0;
    }
}

void init_borrowers() {
    for (int i = 0; i < MAX_BORROWERS; i++) {
        borrowers[i].books_borrowed = 0;
    }
}

void add_book(char *title, char *author, int quantity) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, title);
            strcpy(books[i].author, author);
            books[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Book limit reached.\n");
}

void borrow_book(char *name, char *title) {
    for (int i = 0; i < MAX_BORROWERS; i++) {
        if (strcmp(borrowers[i].name, name) == 0) {
            for (int j = 0; j < MAX_BOOKS; j++) {
                if (strcmp(books[j].title, title) == 0) {
                    if (books[j].quantity > borrowers[i].books_borrowed) {
                        borrowers[i].borrowed_books[borrowers[i].books_borrowed++] = books[j];
                        books[j].quantity--;
                        return;
                    }
                }
            }
        }
    }

    printf("Error: Book not found or unavailable.\n");
}

int main() {
    init_books();
    init_borrowers();

    add_book("The Lord of the Flies", "William Golding", 5);
    add_book("To Kill a Mockingbird", "Harper Lee", 3);
    add_book("The Great Gatsby", "F. Scott Fitzgerald", 2);

    borrow_book("John Doe", "The Lord of the Flies");
    borrow_book("Jane Doe", "To Kill a Mockingbird");

    for (int i = 0; i < MAX_BORROWERS; i++) {
        printf("Borrower: %s, Books borrowed: %d\n", borrowers[i].name, borrowers[i].books_borrowed);
    }

    return 0;
}