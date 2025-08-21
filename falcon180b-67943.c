//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>

#define MAX_BOOK_TITLE_LENGTH 100
#define MAX_BOOK_AUTHOR_LENGTH 100
#define MAX_BOOK_DESCRIPTION_LENGTH 500
#define MAX_BOOKS 50

typedef struct {
    char title[MAX_BOOK_TITLE_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    char description[MAX_BOOK_DESCRIPTION_LENGTH];
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, char* description) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Maximum number of books reached.\n");
        return;
    }

    strcpy(books[numBooks].title, title);
    strcpy(books[numBooks].author, author);
    strcpy(books[numBooks].description, description);

    numBooks++;
}

void printBook(Book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Description: %s\n", book.description);
}

void displayBooks(Book* books, int numBooks) {
    printf("Book List:\n");

    for (int i = 0; i < numBooks; i++) {
        printBook(books[i]);
    }
}

void main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Great Gatsby", "F. Scott Fitzgerald", "A novel about the American Dream");
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", "A novel about racial injustice");
    addBook(books, numBooks, "1984", "George Orwell", "A dystopian novel about government surveillance");

    displayBooks(books, numBooks);
}