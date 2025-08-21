//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024

struct book {
    char *title;
    char *author;
    char *text;
    int num_pages;
};

struct library {
    struct book *books;
    int num_books;
};

int main() {
    // Create a library
    struct library lib;
    lib.num_books = 0;
    lib.books = NULL;

    // Load a book from a file
    FILE *fp = fopen("book.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }
    char buffer[BUFFER_SIZE];
    char *title = NULL;
    char *author = NULL;
    char *text = NULL;
    int num_pages = 0;
    while (fgets(buffer, BUFFER_SIZE, fp) != NULL) {
        if (strncmp(buffer, "Title: ", 7) == 0) {
            title = strdup(buffer + 7);
        } else if (strncmp(buffer, "Author: ", 8) == 0) {
            author = strdup(buffer + 8);
        } else if (strncmp(buffer, "Text: ", 6) == 0) {
            text = strdup(buffer + 6);
        } else if (strncmp(buffer, "Pages: ", 7) == 0) {
            num_pages = atoi(buffer + 7);
        }
    }
    fclose(fp);

    // Create a new book
    struct book book;
    book.title = title;
    book.author = author;
    book.text = text;
    book.num_pages = num_pages;

    // Add the book to the library
    lib.books = realloc(lib.books, (lib.num_books + 1) * sizeof(struct book));
    lib.books[lib.num_books] = book;
    lib.num_books++;

    // Print the book
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Text: %s\n", book.text);
    printf("Pages: %d\n", book.num_pages);

    // Free the memory allocated for the book
    free(title);
    free(author);
    free(text);

    // Free the memory allocated for the library
    free(lib.books);

    return EXIT_SUCCESS;
}