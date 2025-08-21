//Gemma-7B DATASET v1.0 Category: Music Library Management System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOKS 100
#define MAX_BorrowERS 50

typedef struct Book {
    char title[50];
    char author[50];
    int quantity;
} Book;

typedef struct Borrower {
    char name[50];
    int borrowedBooks;
    Book borrowedBooksList[MAX_BOOKS];
} Borrower;

Book books[MAX_BOOKS];
Borrower borrowers[MAX_BorrowERS];

void initializeBooks() {
    for (int i = 0; i < MAX_BOOKS; i++) {
        books[i].quantity = 0;
    }
}

void initializeBorrowers() {
    for (int i = 0; i < MAX_BorrowERS; i++) {
        borrowers[i].borrowedBooks = 0;
    }
}

void addBook(char *title, char *author, int quantity) {
    Book newBook;
    strcpy(newBook.title, title);
    strcpy(newBook.author, author);
    newBook.quantity = quantity;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (books[i].quantity == 0) {
            strcpy(books[i].title, newBook.title);
            strcpy(books[i].author, newBook.author);
            books[i].quantity = newBook.quantity;
            return;
        }
    }

    printf("Error: Library is full!\n");
}

void borrowBook(char *name, char *title) {
    Book bookToBorrow;
    Borrower borrowerToBorrowFrom;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            bookToBorrow = books[i];
            break;
        }
    }

    for (int i = 0; i < MAX_BorrowERS; i++) {
        if (strcmp(borrowers[i].name, name) == 0) {
            borrowerToBorrowFrom = borrowers[i];
            break;
        }
    }

    if (bookToBorrow.quantity > 0 && borrowerToBorrowFrom.borrowedBooks < MAX_BorrowERS) {
        borrowerToBorrowFrom.borrowedBooks++;
        borrowerToBorrowFrom.borrowedBooksList[borrowerToBorrowFrom.borrowedBooks - 1] = bookToBorrow;
        bookToBorrow.quantity--;
        printf("Book borrowed successfully!\n");
    } else {
        printf("Error: Book is unavailable or borrower has reached their limit.\n");
    }
}

void returnBook(char *name, char *title) {
    Book bookToReturn;
    Borrower borrowerToReturnBookTo;

    for (int i = 0; i < MAX_BOOKS; i++) {
        if (strcmp(books[i].title, title) == 0) {
            bookToReturn = books[i];
            break;
        }
    }

    for (int i = 0; i < MAX_BorrowERS; i++) {
        if (strcmp(borrowers[i].name, name) == 0) {
            borrowerToReturnBookTo = borrowers[i];
            break;
        }
    }

    if (bookToReturn.quantity < bookToReturn.quantity) {
        borrowerToReturnBookTo.borrowedBooks--;
        for (int i = 0; i < borrowerToReturnBookTo.borrowedBooks; i++) {
            if (strcmp(borrowers[i].borrowedBooksList[i].title, title) == 0) {
                books[i].quantity++;
                break;
            }
        }
        printf("Book returned successfully!\n");
    } else {
        printf("Error: Book is not available in the library.\n");
    }
}

int main() {
    initializeBooks();
    initializeBorrowers();

    addBook("The Lord of the Flies", "William Golding", 5);
    addBook("To Kill a Mockingbird", "Harper Lee", 3);
    addBook("The Great Gatsby", "F. Scott Fitzgerald", 2);

    borrowBook("John Doe", "The Lord of the Flies");
    borrowBook("Jane Doe", "To Kill a Mockingbird");
    returnBook("John Doe", "The Lord of the Flies");

    return 0;
}