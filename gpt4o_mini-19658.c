//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define BUFFER_SIZE 1024

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char *content;
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initLibrary(Library *library) {
    library->count = 0;
}

void addBook(Library *library, const char *title, const char *author, const char *content) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full!\n");
        return;
    }
    
    strncpy(library->books[library->count].title, title, MAX_TITLE_LENGTH);
    strncpy(library->books[library->count].author, author, MAX_AUTHOR_LENGTH);
    
    library->books[library->count].content = malloc(strlen(content) + 1);
    if (library->books[library->count].content == NULL) {
        perror("Failed to allocate memory for book content");
        exit(EXIT_FAILURE);
    }
    strcpy(library->books[library->count].content, content);
    
    library->count++;
    printf("Book '%s' by %s added to the library.\n", title, author);
}

void displayBooks(Library *library) {
    printf("Available books:\n");
    for (int i = 0; i < library->count; i++) {
        printf("%d: %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void readBook(Library *library, int index) {
    if (index < 0 || index >= library->count) {
        printf("Invalid book index!\n");
        return;
    }
    
    printf("\nReading '%s' by %s...\n", library->books[index].title, library->books[index].author);
    printf("%s\n", library->books[index].content);
}

void freeLibrary(Library *library) {
    for (int i = 0; i < library->count; i++) {
        free(library->books[i].content);
    }
}

int main() {
    Library myLibrary;
    initLibrary(&myLibrary);

    addBook(&myLibrary, "1984", "George Orwell", "It was a bright cold day in April, and the clocks were striking thirteen.");
    addBook(&myLibrary, "Brave New World", "Aldous Huxley", "A squat grey building of a block of flats anchored the street.");
    addBook(&myLibrary, "Fahrenheit 451", "Ray Bradbury", "It was a pleasure to burn.");
    
    int choice;
    
    while (1) {
        printf("\n--- E-book Reader Menu ---\n");
        printf("1. Display books\n");
        printf("2. Read a book\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayBooks(&myLibrary);
                break;
            case 2:
                printf("Enter the book index to read (1 to %d): ", myLibrary.count);
                int index;
                scanf("%d", &index);
                readBook(&myLibrary, index - 1);
                break;
            case 3:
                freeLibrary(&myLibrary);
                printf("Exiting the program. Goodbye!\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}