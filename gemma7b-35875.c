//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

void addBook(Book book) {
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            books[i] = book;
            return;
        }
    }

    printf("Error: Library is full.\n");
}

void borrowBook(Borrower borrower) {
    int book_index = -1;
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].title == borrower.borrowed_books[book_index].title) {
            books[i].quantity--;
            borrower.books_borrowed++;
            book_index++;
            return;
        }
    }

    printf("Error: Book not found.\n");
}

void returnBook(Borrower borrower) {
    int book_index = -1;
    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].title == borrower.borrowed_books[book_index].title) {
            books[i].quantity++;
            borrower.books_borrowed--;
            book_index++;
            return;
        }
    }

    printf("Error: Book not found.\n");
}

int main() {
    Book book1 = {"The Road", "Cormac McCarthy", 5};
    addBook(book1);

    Borrower borrower1 = {"John Doe", 0, {}};
    borrowBook(borrower1);

    returnBook(borrower1);

    return 0;
}