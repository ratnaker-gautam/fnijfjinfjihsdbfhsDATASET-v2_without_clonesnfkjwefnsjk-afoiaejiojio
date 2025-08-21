//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: excited
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WIDTH 80
#define MAX_HEIGHT 20

// Structure to hold the book information
typedef struct {
    char title[50];
    char author[50];
    char chapter[50];
    int pages;
} book_t;

// Function to read a book from a file
book_t read_book(const char* file_name) {
    // Open the file in read mode
    FILE* file = fopen(file_name, "r");

    // Check if the file is valid
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", file_name);
        return;
    }

    // Read the book title
    char title[50];
    fgets(title, 50, file);
    title[strcspn(title, "\n")] = '\0'; // Remove the newline character

    // Read the author
    char author[50];
    fgets(author, 50, file);
    author[strcspn(author, "\n")] = '\0'; // Remove the newline character

    // Read the chapter
    char chapter[50];
    fgets(chapter, 50, file);
    chapter[strcspn(chapter, "\n")] = '\0'; // Remove the newline character

    // Read the number of pages
    int pages;
    fscanf(file, "%d", &pages);

    // Close the file
    fclose(file);

    // Return the book information
    book_t book = {
        .title = title,
        .author = author,
        .chapter = chapter,
        .pages = pages
    };
    return book;
}

// Function to display the book
void display_book(book_t book) {
    // Print the book title
    printf("--- %s ---\n", book.title);

    // Print the author
    printf("By: %s\n", book.author);

    // Print the chapter
    printf("Chapter: %s\n", book.chapter);

    // Print the number of pages
    printf("Pages: %d\n", book.pages);
}

int main() {
    // Ask the user for the book file name
    printf("Enter the file name of the book: ");
    char file_name[50];
    fgets(file_name, 50, stdin);

    // Read the book from the file
    book_t book = read_book(file_name);

    // Display the book
    display_book(book);

    return 0;
}