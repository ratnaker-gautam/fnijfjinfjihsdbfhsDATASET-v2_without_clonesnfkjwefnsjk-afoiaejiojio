//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 10
#define MAX_TITLE_LEN 100
#define MAX_AUTHOR_LEN 50
#define MAX_DESCRIPTION_LEN 200
#define MAX_PAGES 1000

typedef struct {
    char title[MAX_TITLE_LEN];
    char author[MAX_AUTHOR_LEN];
    char description[MAX_DESCRIPTION_LEN];
    int pages;
} Book;

void addBook(Book* library, int numBooks, char* title, char* author, char* description, int pages) {
    if (numBooks >= MAX_BOOKS) {
        printf("Library is full. Cannot add more books.\n");
        return;
    }

    strncpy(library[numBooks].title, title, MAX_TITLE_LEN);
    strncpy(library[numBooks].author, author, MAX_AUTHOR_LEN);
    strncpy(library[numBooks].description, description, MAX_DESCRIPTION_LEN);
    library[numBooks].pages = pages;

    numBooks++;
}

void printLibrary(Book* library, int numBooks) {
    printf("Library:\n");
    for (int i = 0; i < numBooks; i++) {
        printf("Title: %s\n", library[i].title);
        printf("Author: %s\n", library[i].author);
        printf("Description: %s\n", library[i].description);
        printf("Pages: %d\n\n", library[i].pages);
    }
}

int main() {
    Book library[MAX_BOOKS];
    int numBooks = 0;

    addBook(library, numBooks, "The Great Gatsby", "F. Scott Fitzgerald", "A novel about the American Dream", 180);
    addBook(library, numBooks, "To Kill a Mockingbird", "Harper Lee", "A novel about racial injustice", 281);
    addBook(library, numBooks, "1984", "George Orwell", "A dystopian novel about government surveillance", 328);

    printLibrary(library, numBooks);

    return 0;
}