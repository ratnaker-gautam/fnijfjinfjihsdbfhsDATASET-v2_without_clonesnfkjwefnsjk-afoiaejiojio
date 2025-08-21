//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOKS 100
#define TITLE_LENGTH 50
#define AUTHOR_LENGTH 50

typedef struct {
    char title[TITLE_LENGTH];
    char author[AUTHOR_LENGTH];
} Book;

typedef struct {
    Book *books;
    size_t size;
    size_t capacity;
} Library;

Library* create_library(size_t initial_capacity) {
    Library *library = (Library *)malloc(sizeof(Library));
    if (!library) {
        perror("Failed to create library");
        exit(EXIT_FAILURE);
    }
    library->books = (Book *)malloc(initial_capacity * sizeof(Book));
    if (!library->books) {
        perror("Failed to allocate books array");
        free(library);
        exit(EXIT_FAILURE);
    }
    library->size = 0;
    library->capacity = initial_capacity;
    return library;
}

void destroy_library(Library *library) {
    if (library) {
        free(library->books);
        free(library);
    }
}

void add_book(Library *library, const char *title, const char *author) {
    if (library->size >= library->capacity) {
        library->capacity *= 2;
        library->books = (Book *)realloc(library->books, library->capacity * sizeof(Book));
        if (!library->books) {
            perror("Failed to reallocate memory for books array");
            exit(EXIT_FAILURE);
        }
    }
    strncpy(library->books[library->size].title, title, TITLE_LENGTH);
    strncpy(library->books[library->size].author, author, AUTHOR_LENGTH);
    library->size++;
}

void display_books(const Library *library) {
    printf("Library contains %zu books:\n", library->size);
    for (size_t i = 0; i < library->size; i++) {
        printf("%zu: %s by %s\n", i + 1, library->books[i].title, library->books[i].author);
    }
}

void remove_book(Library *library, size_t index) {
    if (index >= library->size) {
        printf("Index out of bounds. No book removed.\n");
        return;
    }
    for (size_t i = index; i < library->size - 1; i++) {
        library->books[i] = library->books[i + 1];
    }
    library->size--;
}

int main() {
    Library *myLibrary = create_library(2);
    
    add_book(myLibrary, "Pride and Prejudice", "Jane Austen");
    add_book(myLibrary, "1984", "George Orwell");
    add_book(myLibrary, "Moby Dick", "Herman Melville");
    
    display_books(myLibrary);

    printf("\nRemoving the second book:\n");
    remove_book(myLibrary, 1);
    display_books(myLibrary);

    printf("\nAdding a new book:\n");
    add_book(myLibrary, "To Kill a Mockingbird", "Harper Lee");
    display_books(myLibrary);

    destroy_library(myLibrary);
    
    return 0;
}