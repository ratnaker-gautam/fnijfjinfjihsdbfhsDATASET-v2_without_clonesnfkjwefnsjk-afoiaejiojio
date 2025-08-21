//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: future-proof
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
        printf("Error: Cannot add more than %d books.\n", MAX_BOOKS);
        return;
    }

    strcpy(books[numBooks].title, title);
    strcpy(books[numBooks].author, author);
    books[numBooks].pages = pages;

    numBooks++;
}

void printBook(Book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Pages: %d\n", book.pages);
}

void searchBook(Book* books, int numBooks, char* searchTerm) {
    int i;

    for (i = 0; i < numBooks; i++) {
        if (strstr(books[i].title, searchTerm)!= NULL || strstr(books[i].author, searchTerm)!= NULL) {
            printBook(books[i]);
        }
    }
}

int main() {
    Book books[MAX_BOOKS];
    int numBooks = 0;

    addBook(books, numBooks, "The Great Gatsby", "F. Scott Fitzgerald", 180);
    addBook(books, numBooks, "To Kill a Mockingbird", "Harper Lee", 281);
    addBook(books, numBooks, "1984", "George Orwell", 328);

    printf("Number of books: %d\n", numBooks);

    searchBook(books, numBooks, "Fitzgerald");

    return 0;
}