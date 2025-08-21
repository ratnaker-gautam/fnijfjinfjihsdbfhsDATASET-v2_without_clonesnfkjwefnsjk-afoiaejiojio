//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    int pages;
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: maximum number of books reached.\n");
        return;
    }

    strcpy(books[numBooks].title, title);
    strcpy(books[numBooks].author, author);
    books[numBooks].pages = pages;

    numBooks++;
}

void displayBooks(Book* books, int numBooks) {
    printf("Number of books: %d\n", numBooks);

    for (int i = 0; i < numBooks; i++) {
        printf("Book %d:\n", i+1);
        printf("Title: %s\n", books[i].title);
        printf("Author: %s\n", books[i].author);
        printf("Pages: %d\n\n", books[i].pages);
    }
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Great Gatsby", "F. Scott Fitzgerald", 180);
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", 281);
    addBook(books, numBooks, "Pride and Prejudice", "Jane Austen", 279);

    displayBooks(books, numBooks);

    return 0;
}