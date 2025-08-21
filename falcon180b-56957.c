//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_PUBLISHER_LENGTH 50
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char publisher[MAX_PUBLISHER_LENGTH];
    int pages;
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, char* publisher, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Too many books.\n");
        return;
    }

    strcpy(books[numBooks].title, title);
    strcpy(books[numBooks].author, author);
    strcpy(books[numBooks].publisher, publisher);
    books[numBooks].pages = pages;

    numBooks++;
}

void displayBooks(Book* books, int numBooks) {
    for (int i = 0; i < numBooks; i++) {
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Publisher: %s\n", books[i].publisher);
        printf("Pages: %d\n\n", books[i].pages);
    }
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Catcher in the Rye", "J.D. Salinger", "Little, Brown and Company", 277);
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", "J. B. Lippincott & Co.", 281);
    addBook(books, numBooks, "Pride and Prejudice", "Jane Austen", "T. Egerton, Whitehall", 279);

    displayBooks(books, numBooks);

    return 0;
}