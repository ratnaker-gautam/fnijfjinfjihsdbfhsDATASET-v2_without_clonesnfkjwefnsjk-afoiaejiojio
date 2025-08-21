//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structure of an ebook
typedef struct {
    char *title;
    char *author;
    int num_pages;
    char **pages;
} ebook;

// Create a new ebook
ebook *new_ebook(char *title, char *author, int num_pages) {
    ebook *book = malloc(sizeof(ebook));
    book->title = malloc(strlen(title) + 1);
    strcpy(book->title, title);
    book->author = malloc(strlen(author) + 1);
    strcpy(book->author, author);
    book->num_pages = num_pages;
    book->pages = malloc(num_pages * sizeof(char *));
    for (int i = 0; i < num_pages; i++) {
        book->pages[i] = malloc(1024);
    }
    return book;
}

// Free the memory allocated for an ebook
void free_ebook(ebook *book) {
    free(book->title);
    free(book->author);
    for (int i = 0; i < book->num_pages; i++) {
        free(book->pages[i]);
    }
    free(book->pages);
    free(book);
}

// Print the information about an ebook
void print_ebook(ebook *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Number of pages: %d\n", book->num_pages);
}

// Read an ebook from a file
ebook *read_ebook(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char title[1024];
    char author[1024];
    int num_pages;
    fscanf(fp, "%s %s %d", title, author, &num_pages);

    ebook *book = new_ebook(title, author, num_pages);

    for (int i = 0; i < num_pages; i++) {
        fgets(book->pages[i], 1024, fp);
    }

    fclose(fp);

    return book;
}

// Write an ebook to a file
void write_ebook(ebook *book, char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        return;
    }

    fprintf(fp, "%s %s %d\n", book->title, book->author, book->num_pages);

    for (int i = 0; i < book->num_pages; i++) {
        fputs(book->pages[i], fp);
    }

    fclose(fp);
}

// Main function
int main() {
    // Create a new ebook
    ebook *book = new_ebook("The Art of Computer Programming", "Donald Knuth", 3);

    // Set the pages of the ebook
    strcpy(book->pages[0], "Page 1");
    strcpy(book->pages[1], "Page 2");
    strcpy(book->pages[2], "Page 3");

    // Print the information about the ebook
    print_ebook(book);

    // Write the ebook to a file
    write_ebook(book, "ebook.txt");

    // Free the memory allocated for the ebook
    free_ebook(book);

    return 0;
}