//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: thoughtful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structure to represent a book
typedef struct {
    char title[100];
    char author[100];
    char content[10000];
} Book;

// Function to read a book from a file
Book* read_book(char* filename) {
    // Open the file
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file\n");
        return NULL;
    }

    // Allocate memory for the book
    Book* book = malloc(sizeof(Book));
    if (book == NULL) {
        printf("Error allocating memory\n");
        fclose(file);
        return NULL;
    }

    // Read the title of the book
    fgets(book->title, 100, file);

    // Read the author of the book
    fgets(book->author, 100, file);

    // Read the content of the book
    char line[1000];
    while (fgets(line, 1000, file)) {
        strcat(book->content, line);
    }

    // Close the file
    fclose(file);

    // Return the book
    return book;
}

// Function to print a book
void print_book(Book* book) {
    // Print the title of the book
    printf("Title: %s\n", book->title);

    // Print the author of the book
    printf("Author: %s\n", book->author);

    // Print the content of the book
    printf("Content: %s\n", book->content);
}

// Function to free the memory allocated for a book
void free_book(Book* book) {
    // Free the memory allocated for the book's title
    free(book->title);

    // Free the memory allocated for the book's author
    free(book->author);

    // Free the memory allocated for the book's content
    free(book->content);

    // Free the memory allocated for the book
    free(book);
}

int main() {
    // Read the book from the file
    Book* book = read_book("book.txt");

    // Print the book
    print_book(book);

    // Free the memory allocated for the book
    free_book(book);

    return 0;
}