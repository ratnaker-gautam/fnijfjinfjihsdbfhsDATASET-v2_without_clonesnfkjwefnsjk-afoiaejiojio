//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A simple struct to represent a book
typedef struct book {
    char *title;
    char *author;
    char *content;
} book;

// A function to read a book from a file
book *read_book(char *filename) {
    // Open the file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        return NULL;
    }

    // Get the file size
    fseek(file, 0, SEEK_END);
    long size = ftell(file);
    fseek(file, 0, SEEK_SET);

    // Allocate memory for the book
    book *b = malloc(sizeof(book));
    if (b == NULL) {
        printf("Error allocating memory for book\n");
        fclose(file);
        return NULL;
    }

    // Read the book's title
    char *title = malloc(size);
    if (title == NULL) {
        printf("Error allocating memory for title\n");
        free(b);
        fclose(file);
        return NULL;
    }
    fgets(title, size, file);

    // Read the book's author
    char *author = malloc(size);
    if (author == NULL) {
        printf("Error allocating memory for author\n");
        free(b);
        free(title);
        fclose(file);
        return NULL;
    }
    fgets(author, size, file);

    // Read the book's content
    char *content = malloc(size);
    if (content == NULL) {
        printf("Error allocating memory for content\n");
        free(b);
        free(title);
        free(author);
        fclose(file);
        return NULL;
    }
    while (!feof(file)) {
        fgets(content, size, file);
    }

    // Close the file
    fclose(file);

    // Set the book's fields
    b->title = title;
    b->author = author;
    b->content = content;

    // Return the book
    return b;
}

// A function to free the memory allocated for a book
void free_book(book *b) {
    // Free the book's title
    free(b->title);

    // Free the book's author
    free(b->author);

    // Free the book's content
    free(b->content);

    // Free the book itself
    free(b);
}

// A function to print a book
void print_book(book *b) {
    // Print the book's title
    printf("Title: %s\n", b->title);

    // Print the book's author
    printf("Author: %s\n", b->author);

    // Print the book's content
    printf("Content: %s\n", b->content);
}

int main() {
    // Read a book from a file
    book *b = read_book("book.txt");
    if (b == NULL) {
        return 1;
    }

    // Print the book
    print_book(b);

    // Free the memory allocated for the book
    free_book(b);

    return 0;
}