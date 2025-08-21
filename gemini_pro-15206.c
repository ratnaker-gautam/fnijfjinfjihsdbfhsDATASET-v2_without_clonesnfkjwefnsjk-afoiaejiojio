//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Book structure
typedef struct Book {
    char title[50];
    char author[50];
    int num_pages;
    char text[10000];
} Book;

// Function to read a book from a file
Book read_book(char *filename) {
    FILE *fp;
    Book book;

    // Open the file
    fp = fopen(filename, "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Read the title
    fgets(book.title, 50, fp);

    // Read the author
    fgets(book.author, 50, fp);

    // Read the number of pages
    fscanf(fp, "%d", &book.num_pages);

    // Read the text
    char line[100];
    while (fgets(line, 100, fp) != NULL) {
        strcat(book.text, line);
    }

    // Close the file
    fclose(fp);

    return book;
}

// Function to print a book
void print_book(Book book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Number of pages: %d\n", book.num_pages);
    printf("Text:\n%s\n", book.text);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    // Read the book
    Book book = read_book(argv[1]);

    // Print the book
    print_book(book);

    return 0;
}