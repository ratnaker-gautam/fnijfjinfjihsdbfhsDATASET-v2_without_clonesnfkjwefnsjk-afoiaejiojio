//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 100
#define MAX_AUTHOR_LENGTH 100
#define MAX_CONTENT_LENGTH 1000

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char content[MAX_CONTENT_LENGTH];
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    int count;
} Library;

void initializeLibrary(Library *lib) {
    lib->count = 0;
}

void addBook(Library *lib, const char *title, const char *author, const char *content) {
    if (lib->count >= MAX_BOOKS) {
        printf("Library is full, unable to add more books.\n");
        return;
    }
    strncpy(lib->books[lib->count].title, title, MAX_TITLE_LENGTH);
    strncpy(lib->books[lib->count].author, author, MAX_AUTHOR_LENGTH);
    strncpy(lib->books[lib->count].content, content, MAX_CONTENT_LENGTH);
    lib->count++;
}

void displayBook(const Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Content:\n%s\n\n", book->content);
}

void displayLibrary(const Library *lib) {
    printf("Library contains %d book(s):\n", lib->count);
    for (int i = 0; i < lib->count; i++) {
        printf("Book %d:\n", i + 1);
        displayBook(&lib->books[i]);
    }
}

void readBook(const Library *lib, int index) {
    if (index < 0 || index >= lib->count) {
        printf("Invalid book index!\n");
        return;
    }
    printf("Reading book: %s\n", lib->books[index].title);
    printf("%s\n", lib->books[index].content);
}

int main() {
    Library myLibrary;
    initializeLibrary(&myLibrary);
    
    addBook(&myLibrary, "Mathematical Thought", "John Doe", 
            "This book explores the nature of mathematical thinking...");
    addBook(&myLibrary, "Calculus Simplified", "Jane Smith", 
            "An intuitive approach to the fundamental concepts of calculus...");
    addBook(&myLibrary, "Geometry Basics", "Alice Johnson", 
            "Understanding shapes, sizes, and the properties of space...");
    
    int choice, bookIndex;
    
    while (1) {
        printf("\nE-Book Reader Menu:\n");
        printf("1. Display all books\n");
        printf("2. Read a book\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayLibrary(&myLibrary);
                break;
            case 2:
                printf("Enter the book number to read (1-%d): ", myLibrary.count);
                scanf("%d", &bookIndex);
                readBook(&myLibrary, bookIndex - 1);
                break;
            case 3:
                printf("Exiting the E-Book Reader. Happy reading!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}