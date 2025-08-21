//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 1000
#define MAX_BOOKS 100

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *author, const char *content) {
    if (library->count < MAX_BOOKS) {
        strcpy(library->books[library->count].title, title);
        strcpy(library->books[library->count].author, author);
        strcpy(library->books[library->count].content, content);
        library->count++;
    } else {
        printf("Library is full. Cannot add more books.\n");
    }
}

void displayBooks(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }
    for (int i = 0; i < library->count; i++) {
        printf("Book %d:\n", i + 1);
        printf("Title: %s\nAuthor: %s\n\n", library->books[i].title, library->books[i].author);
    }
}

void readBook(const Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index.\n");
        return;
    }
    printf("Reading '%s' by %s:\n\n", library->books[index].title, library->books[index].author);
    printf("%s\n", library->books[index].content);
}

void searchBook(const Library *library, const char *keyword) {
    int found = 0;
    for (int i = 0; i < library->count; i++) {
        if (strstr(library->books[i].title, keyword) || strstr(library->books[i].author, keyword)) {
            printf("Found: '%s' by %s\n", library->books[i].title, library->books[i].author);
            found++;
        }
    }
    if (found == 0) {
        printf("No books found containing: %s\n", keyword);
    }
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);
    
    addBook(&myLibrary, "The Great Gatsby", "F. Scott Fitzgerald", "In my younger and more vulnerable years my father gave me some advice...");
    addBook(&myLibrary, "To Kill a Mockingbird", "Harper Lee", "When he was nearly thirteen, my brother Jem got his arm badly broken at the elbow...");
    addBook(&myLibrary, "1984", "George Orwell", "It was a bright cold day in April, and the clocks were striking thirteen...");
    
    displayBooks(&myLibrary);
    
    printf("Enter book index to read (1 to %d): ", myLibrary.count);
    int index;
    scanf("%d", &index);
    readBook(&myLibrary, index - 1);

    char searchKeyword[50];
    printf("\nEnter a keyword to search for books: ");
    scanf("%s", searchKeyword);
    searchBook(&myLibrary, searchKeyword);
    
    return 0;
}