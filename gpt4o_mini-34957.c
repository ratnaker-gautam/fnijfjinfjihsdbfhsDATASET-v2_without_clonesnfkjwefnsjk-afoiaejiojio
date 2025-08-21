//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 100
#define AUTHOR_LENGTH 100

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
    int year;
    char category[20];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, char *title, char *author, int year, char *category) {
    if (lib->count < MAX_BOOKS) {
        strcpy(lib->books[lib->count].title, title);
        strcpy(lib->books[lib->count].author, author);
        lib->books[lib->count].year = year;
        strcpy(lib->books[lib->count].category, category);
        lib->count++;
        printf("Book added: '%s' by %s (%d) - Category: %s\n", title, author, year, category);
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

void displayBooks(Library *lib) {
    printf("\nLibrary Inventory:\n");
    printf("-------------------\n");
    for (int i = 0; i < lib->count; i++) {
        printf("Title: '%s', Author: '%s', Year: %d, Category: '%s'\n",
               lib->books[i].title, lib->books[i].author, lib->books[i].year, lib->books[i].category);
    }
}

void searchBookByTitle(Library *lib, char *title) {
    printf("\nSearching for title: '%s'\n", title);
    int found = 0;

    for (int i = 0; i < lib->count; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            printf("Found Book: '%s' by %s (%d) - Category: '%s'\n",
                   lib->books[i].title, lib->books[i].author, lib->books[i].year, lib->books[i].category);
            found = 1;
        }
    }
    if (!found) {
        printf("No book found with the title '%s'.\n", title);
    }
}

void searchBookByAuthor(Library *lib, char *author) {
    printf("\nSearching for author: '%s'\n", author);
    int found = 0;

    for (int i = 0; i < lib->count; i++) {
        if (strcmp(lib->books[i].author, author) == 0) {
            printf("Found Book: '%s' by %s (%d) - Category: '%s'\n",
                   lib->books[i].title, lib->books[i].author, lib->books[i].year, lib->books[i].category);
            found = 1;
        }
    }
    if (!found) {
        printf("No book found by '%s'.\n", author);
    }
}

void deleteBook(Library *lib, char *title) {
    int found = 0;
    for (int i = 0; i < lib->count; i++) {
        if (strcmp(lib->books[i].title, title) == 0) {
            found = 1;
            for (int j = i; j < lib->count - 1; j++) {
                lib->books[j] = lib->books[j + 1];
            }
            lib->count--;
            printf("Book '%s' has been deleted.\n", title);
            break;
        }
    }
    if (!found) {
        printf("Book '%s' not found in library.\n", title);
    }
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);

    addBook(&myLibrary, "1984", "George Orwell", 1949, "Dystopian");
    addBook(&myLibrary, "To Kill a Mockingbird", "Harper Lee", 1960, "Fiction");
    addBook(&myLibrary, "The Great Gatsby", "F. Scott Fitzgerald", 1925, "Classic");

    displayBooks(&myLibrary);

    searchBookByTitle(&myLibrary, "1984");
    searchBookByAuthor(&myLibrary, "Harper Lee");

    deleteBook(&myLibrary, "The Great Gatsby");
    displayBooks(&myLibrary);

    return 0;
}