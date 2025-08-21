//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BOOK_SIZE 10000
#define MAX_PAGES 50

// Structure to store book information
typedef struct {
    char title[50];
    char author[50];
    int pages;
    char text[MAX_BOOK_SIZE];
} Book;

// Function to read a book from a file
Book read_book(const char* filename) {
    Book book;
    char line[100];
    int page_count = 0;

    // Open the book file
    FILE* file = fopen(filename, "r");

    // Read the book title and author
    fscanf(file, "%s %s", book.title, book.author);

    // Skip to the first page
    rewind(file);

    // Read each page of the book
    while (fgets(line, 100, file) != NULL) {
        // Count the number of pages
        page_count++;

        // Add the page to the book text
        strcat(book.text, line);
    }

    // Close the book file
    fclose(file);

    // Return the book
    return book;
}

// Function to display a page of the book
void display_page(Book book, int page_number) {
    int page_length = strlen(book.text);
    int start_index = page_number * page_length;
    int end_index = start_index + page_length;

    // Print the page number and page length
    printf("Page %d of %d\n", page_number, page_length);

    // Print the page of text
    printf("%s", book.text + start_index);
}

int main() {
    // Read the book from a file
    Book book = read_book("book.txt");

    // Display the first page
    display_page(book, 1);

    // Ask the user to select a page
    printf("Select a page (1-50): ");
    int page_number = scanf("%d", NULL);

    // Display the selected page
    display_page(book, page_number);

    return 0;
}