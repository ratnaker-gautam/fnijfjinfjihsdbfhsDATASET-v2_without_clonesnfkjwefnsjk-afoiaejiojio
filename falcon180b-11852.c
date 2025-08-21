//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_TITLE_LENGTH 100
#define MAX_BOOK_AUTHOR_LENGTH 50
#define MAX_BOOK_GENRE_LENGTH 30
#define MAX_BOOKS 100

typedef struct {
    char title[MAX_BOOK_TITLE_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    char genre[MAX_BOOK_GENRE_LENGTH];
    int pages;
    int readPages;
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, char* genre, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Maximum number of books reached.\n");
        return;
    }

    strncpy(books[numBooks].title, title, MAX_BOOK_TITLE_LENGTH);
    strncpy(books[numBooks].author, author, MAX_BOOK_AUTHOR_LENGTH);
    strncpy(books[numBooks].genre, genre, MAX_BOOK_GENRE_LENGTH);
    books[numBooks].pages = pages;
    books[numBooks].readPages = 0;

    numBooks++;
}

void displayBooks(Book* books, int numBooks) {
    printf("Books:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("%d. %s by %s (%s) - %d pages\n", i+1, books[i].title, books[i].author, books[i].genre, books[i].pages);
    }
}

void startReading(Book* books, int numBooks, int bookIndex) {
    if (bookIndex >= numBooks || bookIndex < 0) {
        printf("Error: Invalid book index.\n");
        return;
    }

    printf("You start reading %s...\n", books[bookIndex].title);
}

void updateReadPages(Book* books, int numBooks, int bookIndex) {
    if (bookIndex >= numBooks || bookIndex < 0) {
        printf("Error: Invalid book index.\n");
        return;
    }

    int pagesRead = books[bookIndex].pages - books[bookIndex].readPages;
    printf("You have read %d pages of %s.\n", pagesRead, books[bookIndex].title);
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Catcher in the Rye", "J.D. Salinger", "Fiction", 277);
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", "Fiction", 281);
    addBook(books, numBooks, "Pride and Prejudice", "Jane Austen", "Romance", 279);

    displayBooks(books, numBooks);

    int bookIndex;
    printf("Enter the index of the book you want to start reading: ");
    scanf("%d", &bookIndex);
    startReading(books, numBooks, bookIndex);

    updateReadPages(books, numBooks, bookIndex);

    return 0;
}