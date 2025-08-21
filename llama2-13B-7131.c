//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_BOOK_NAME_LENGTH 20
#define MAX_AUTHOR_NAME_LENGTH 20
#define MAX_PAGE_COUNT 100

// Structure to store book information
typedef struct {
    char name[MAX_BOOK_NAME_LENGTH];
    char author[MAX_AUTHOR_NAME_LENGTH];
    int page_count;
} book_t;

// Function to read a book from a file
book_t read_book(const char* file_path) {
    // Open the file in read mode
    FILE* file = fopen(file_path, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    // Read the book name, author, and page count
    char line[100];
    gets(line, sizeof(line)); // Ignore the first line, it contains the book name
    gets(line, sizeof(line)); // Read the author name
    int page_count = atoi(line);

    // Create a book structure and return it
    book_t book = {
        .name = line,
        .author = line,
        .page_count = page_count
    };
    return book;
}

// Function to display a book's information
void display_book(const book_t* book) {
    printf("Book: %s\n", book->name);
    printf("Author: %s\n", book->author);
    printf("Page Count: %d\n", book->page_count);
}

// Function to turn pages
void turn_page(book_t* book, int direction) {
    if (direction == 1) {
        book->page_count++;
    } else {
        book->page_count--;
    }

    // Check if the page count is valid
    if (book->page_count < 1) {
        book->page_count = 1;
    } else if (book->page_count > book->page_count) {
        book->page_count = book->page_count;
    }
}

int main() {
    // Load the first book
    book_t book1 = read_book("book1.txt");
    display_book(&book1);

    // Turn pages until the end of the book is reached
    while (book1.page_count > 0) {
        turn_page(&book1, 1);
        display_book(&book1);
    }

    return 0;
}