//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20
#define MAX_BOOK_LENGTH 50

// Structure to store information about a book
typedef struct {
    char title[MAX_BOOK_LENGTH];
    char author[MAX_NAME_LENGTH];
    int pages;
} book_t;

// Function to read a book from a file
book_t read_book(const char* file_name) {
    // Open the file in read mode
    FILE* file = fopen(file_name, "r");

    // Check if the file is empty
    if (feof(file)) {
        printf("Error: File is empty\n");
        return;
    }

    // Read the title of the book
    char title[MAX_BOOK_LENGTH];
    fgets(title, MAX_BOOK_LENGTH, file);

    // Read the author of the book
    char author[MAX_NAME_LENGTH];
    fgets(author, MAX_NAME_LENGTH, file);

    // Read the number of pages
    int pages;
    fscanf(file, "%d", &pages);

    // Return the book information
    book_t book = {title, author, pages};
    return book;
}

// Function to display the book information
void display_book(book_t book) {
    printf("Book Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Pages: %d\n", book.pages);
}

// Function to main function
int main() {
    // Ask the user for the file name
    printf("Enter the file name: ");
    char file_name[50];
    scanf("%s", file_name);

    // Read the book from the file
    book_t book = read_book(file_name);

    // Display the book information
    display_book(book);

    return 0;
}