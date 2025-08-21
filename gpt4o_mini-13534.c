//GPT-4o-mini DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define MAX_TITLE_LENGTH 255
#define MAX_AUTHOR_LENGTH 255

typedef struct {
    char title[MAX_TITLE_LENGTH];
    char author[MAX_AUTHOR_LENGTH];
    char *content; // dynamically allocated memory for book content
    size_t size;   // size of the content
} Book;

typedef struct {
    Book books[MAX_BOOKS];
    size_t count; // number of books added
} Library;

void initializeLibrary(Library *library) {
    library->count = 0;
}

void clearLibrary(Library *library) {
    for (size_t i = 0; i < library->count; ++i) {
        free(library->books[i].content); // free the allocated memory for content
    }
    library->count = 0;
}

void addBook(Library *library) {
    if (library->count >= MAX_BOOKS) {
        printf("Library is full! Cannot add more books.\n");
        return;
    }

    Book *book = &library->books[library->count];
    printf("Enter book title: ");
    fgets(book->title, MAX_TITLE_LENGTH, stdin);
    book->title[strcspn(book->title, "\n")] = 0; // remove newline character

    printf("Enter author's name: ");
    fgets(book->author, MAX_AUTHOR_LENGTH, stdin);
    book->author[strcspn(book->author, "\n")] = 0; // remove newline character

    printf("Enter content for the book (end with an empty line):\n");
    size_t bufferSize = 1024;
    book->content = (char *)malloc(bufferSize);
    if (!book->content) {
        perror("Failed to allocate memory for book content");
        exit(EXIT_FAILURE);
    }

    book->size = 0;
    while(1) {
        char line[256];
        fgets(line, sizeof(line), stdin);
        if (strcmp(line, "\n") == 0) break; // exit on empty line
        
        size_t line_len = strlen(line);
        if (book->size + line_len >= bufferSize) {
            bufferSize *= 2;
            book->content = (char *)realloc(book->content, bufferSize);
            if (!book->content) {
                perror("Failed to reallocate memory for book content");
                exit(EXIT_FAILURE);
            }
        }
        strcat(book->content, line);
        book->size += line_len;
    }

    library->count++;
    printf("Book added successfully!\n\n");
}

void displayBooks(const Library *library) {
    if (library->count == 0) {
        printf("No books in the library.\n");
        return;
    }

    for (size_t i = 0; i < library->count; i++) {
        printf("Book %zu:\n", i + 1);
        printf("Title: %s\n", library->books[i].title);
        printf("Author: %s\n", library->books[i].author);
        printf("Content:\n%s\n", library->books[i].content);
        printf("============================================\n");
    }
}

void menu() {
    printf("Ebook Reader Menu:\n");
    printf("1. Add a book\n");
    printf("2. Display all books\n");
    printf("3. Exit\n");
    printf("Choose an option (1-3): ");
}

int main() {
    Library library;
    initializeLibrary(&library);
    
    int option;

    while (1) {
        menu();
        scanf("%d", &option);
        getchar(); // consume newline after number input

        switch (option) {
            case 1:
                addBook(&library);
                break;
            case 2:
                displayBooks(&library);
                break;
            case 3:
                clearLibrary(&library);
                printf("Exiting the Ebook Reader. Goodbye!\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n\n");
        }
    }

    return 0;
}