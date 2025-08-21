//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 50
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    int pages;
} Book;

void addBook(Book* books, int numBooks, char* title, char* author, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Error: Too many books.\n");
        return;
    }
    strncpy(books[numBooks].title, title, MAX_TITLE_LEN);
    strncpy(books[numBooks].author, author, MAX_AUTHOR_LEN);
    books[numBooks].pages = pages;
    numBooks++;
}

void printBook(Book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Pages: %d\n", book.pages);
}

void searchBook(Book* books, int numBooks, char* search) {
    int i;
    for (i = 0; i < numBooks; i++) {
        if (strstr(books[i].title, search) || strstr(books[i].author, search)) {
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
    addBook(books, numBooks, "Pride and Prejudice", "Jane Austen", 279);

    printf("All books:\n");
    int i;
    for (i = 0; i < numBooks; i++) {
        printBook(books[i]);
    }

    char search[MAX_TITLE_LEN];
    printf("\nEnter a search term: ");
    scanf("%s", search);
    searchBook(books, numBooks, search);

    return 0;
}