//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: medieval
#include <stdio.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_BORROWERS 20

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

typedef struct Borrower {
    char name[50];
    int books_borrowed;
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
    for (int i = 0; i < MAX_BOOKS; i++) {
        for (int j = 0; j < MAX_BORROWERS; j++) {
            if (books[i].title == borrowers[j].books_borrowed) {
                books[i].quantity--;
                borrowers[j].books_borrowed--;
                return;
            }
        }
    }

    printf("Error: Book is not available.\n");
}

int main() {
    Book book1 = {"The Lord of the Rings: The Fellowship of the Ring", "J.R.R. Tolkien", 5};
    addBook(book1);

    Borrower borrower1 = {"John Doe", 0};
    borrowBook(borrower1);

    borrower1.books_borrowed++;
    borrowBook(borrower1);

    printf("Books borrowed by %s: %d\n", borrower1.name, borrower1.books_borrowed);

    return 0;
}