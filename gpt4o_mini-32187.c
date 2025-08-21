//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_RECORDS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 50
#define MAX_GENRE_LENGTH 30

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char genre[MAX_GENRE_LENGTH];
    int year;
} Book;

typedef struct {
    Book books[MAX_RECORDS];
    int count;
} Library;

void initLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, char *title, char *author, char *genre, int year) {
    if (library->count < MAX_RECORDS) {
        strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
        strncpy(library->books[library->count].author, author, MAX_AUTHOR_LENGTH);
        strncpy(library->books[library->count].genre, genre, MAX_GENRE_LENGTH);
        library->books[library->count].year = year;
        library->count++;
    } else {
        printf("Library is full, cannot add more books.\n");
    }
}

void displayLibrary(Library library) {
    if (library.count == 0) {
        printf("Library is empty.\n");
        return;
    }
    for (int i = 0; i < library.count; i++) {
        printf("Book %d:\n", i + 1);
        printf(" Title: %s\n", library.books[i].title);
        printf(" Author: %s\n", library.books[i].author);
        printf(" Genre: %s\n", library.books[i].genre);
        printf(" Year: %d\n\n", library.books[i].year);
    }
}

void searchByAuthor(Library library, char *author) {
    bool found = false;
    for (int i = 0; i < library.count; i++) {
        if (strcmp(library.books[i].author, author) == 0) {
            printf("Found Book:\n");
            printf(" Title: %s\n", library.books[i].title);
            printf(" Genre: %s\n", library.books[i].genre);
            printf(" Year: %d\n\n", library.books[i].year);
            found = true;
        }
    }
    if (!found) {
        printf("No books found by author %s.\n", author);
    }
}

void searchByGenre(Library library, char *genre) {
    bool found = false;
    for (int i = 0; i < library.count; i++) {
        if (strcmp(library.books[i].genre, genre) == 0) {
            printf("Found Book:\n");
            printf(" Title: %s\n", library.books[i].title);
            printf(" Author: %s\n", library.books[i].author);
            printf(" Year: %d\n\n", library.books[i].year);
            found = true;
        }
    }
    if (!found) {
        printf("No books found in genre %s.\n", genre);
    }
}


void sortLibraryByYear(Library *library) {
    for (int i = 0; i < library->count - 1; i++) {
        for (int j = 0; j < library->count - i - 1; j++) {
            if (library->books[j].year > library->books[j + 1].year) {
                Book temp = library->books[j];
                library->books[j] = library->books[j + 1];
                library->books[j + 1] = temp;
            }
        }
    }
}

int main() {
    Library library;
    initLibrary(&library);

    addBook(&library, "The Great Gatsby", "F. Scott Fitzgerald", "Fiction", 1925);
    addBook(&library, "1984", "George Orwell", "Dystopian", 1949);
    addBook(&library, "To Kill a Mockingbird", "Harper Lee", "Fiction", 1960);
    addBook(&library, "The Hobbit", "J.R.R. Tolkien", "Fantasy", 1937);
    addBook(&library, "Brave New World", "Aldous Huxley", "Dystopian", 1932);

    printf("This is our library:\n\n");
    displayLibrary(library);

    printf("Searching for books by George Orwell:\n");
    searchByAuthor(library, "George Orwell");

    printf("Searching for books in the Fiction genre:\n");
    searchByGenre(library, "Fiction");

    printf("Sorting library by year:\n");
    sortLibraryByYear(&library);
    printf("Sorted Library:\n");
    displayLibrary(library);

    return 0;
}