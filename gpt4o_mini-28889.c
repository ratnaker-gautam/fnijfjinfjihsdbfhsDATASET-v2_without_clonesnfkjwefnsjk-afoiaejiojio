//GPT-4o-mini DATASET v1.0 Category: Database Indexing System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_BOOKS 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    int year;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library* library) {
    library->count = 0;
}

void addBook(Library* library, const char* title, const char* author, int year) {
    if (library->count < MAX_BOOKS) {
        strcpy(library->books[library->count].title, title);
        strcpy(library->books[library->count].author, author);
        library->books[library->count].year = year;
        library->count++;
    } else {
        printf("Library is full! Cannot add more books.\n");
    }
}

int compareTitles(const void* a, const void* b) {
    Book* bookA = (Book*)a;
    Book* bookB = (Book*)b;
    return strcmp(bookA->title, bookB->title);
}

int compareAuthors(const void* a, const void* b) {
    Book* bookA = (Book*)a;
    Book* bookB = (Book*)b;
    return strcmp(bookA->author, bookB->author);
}

void indexByTitle(Library* library) {
    qsort(library->books, library->count, sizeof(Book), compareTitles);
    printf("Library indexed by title:\n");
    for (int i = 0; i < library->count; i++) {
        printf("Title: %s, Author: %s, Year: %d\n", library->books[i].title, library->books[i].author, library->books[i].year);
    }
}

void indexByAuthor(Library* library) {
    qsort(library->books, library->count, sizeof(Book), compareAuthors);
    printf("Library indexed by author:\n");
    for (int i = 0; i < library->count; i++) {
        printf("Title: %s, Author: %s, Year: %d\n", library->books[i].title, library->books[i].author, library->books[i].year);
    }
}

void searchByTitle(Library* library, const char* title) {
    for (int i = 0; i < library->count; i++) {
        if (strcmp(library->books[i].title, title) == 0) {
            printf("Found - Title: %s, Author: %s, Year: %d\n", library->books[i].title, library->books[i].author, library->books[i].year);
            return;
        }
    }
    printf("Book titled '%s' not found!\n", title);
}

void searchByAuthor(Library* library, const char* author) {
    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strcmp(library->books[i].author, author) == 0) {
            printf("Found - Title: %s, Author: %s, Year: %d\n", library->books[i].title, library->books[i].author, library->books[i].year);
            found = 1;
        }
    }
    if (!found) {
        printf("No books found authored by '%s'!\n", author);
    }
}

int main() {
    Library library;
    initializeLibrary(&library);

    addBook(&library, "The Hound of the Baskervilles", "Arthur Conan Doyle", 1902);
    addBook(&library, "A Study in Scarlet", "Arthur Conan Doyle", 1887);
    addBook(&library, "The Sign of Four", "Arthur Conan Doyle", 1890);
    addBook(&library, "The Adventures of Sherlock Holmes", "Arthur Conan Doyle", 1892);
    addBook(&library, "The Mysterious Affair at Styles", "Agatha Christie", 1920);
    addBook(&library, "The Murder of Roger Ackroyd", "Agatha Christie", 1926);

    indexByTitle(&library);
    printf("\n");
    indexByAuthor(&library);
    
    printf("\nSearching for 'The Hound of the Baskervilles':\n");
    searchByTitle(&library, "The Hound of the Baskervilles");
    
    printf("\nSearching for books by 'Agatha Christie':\n");
    searchByAuthor(&library, "Agatha Christie");

    return 0;
}