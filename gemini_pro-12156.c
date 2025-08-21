//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a book
typedef struct Book {
    char *title;
    char *author;
    int num_pages;
} Book;

// Function to create a new book
Book *create_book(char *title, char *author, int num_pages) {
    Book *book = malloc(sizeof(Book));
    book->title = strdup(title);
    book->author = strdup(author);
    book->num_pages = num_pages;
    return book;
}

// Function to read a book from a file
Book *read_book(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    char *title = NULL;
    char *author = NULL;
    int num_pages = 0;

    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Title:", 6) == 0) {
            title = strdup(line + 6);
        } else if (strncmp(line, "Author:", 7) == 0) {
            author = strdup(line + 7);
        } else if (strncmp(line, "Pages:", 6) == 0) {
            num_pages = atoi(line + 6);
        }
    }

    fclose(fp);

    return create_book(title, author, num_pages);
}

// Function to print a book
void print_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Pages: %d\n", book->num_pages);
}

// Function to free the memory allocated for a book
void free_book(Book *book) {
    free(book->title);
    free(book->author);
    free(book);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Book *book = read_book(argv[1]);
    if (book == NULL) {
        printf("Error: could not read book from file %s\n", argv[1]);
        return 1;
    }

    print_book(book);
    free_book(book);

    return 0;
}