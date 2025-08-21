//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_WORDS 1000
#define MAX_WORD_LENGTH 50

// Struct to hold the book's data
typedef struct {
    char title[MAX_WORD_LENGTH];
    char author[MAX_WORD_LENGTH];
    int num_pages;
    int num_words;
    char words[MAX_WORDS][MAX_WORD_LENGTH];
} Book;

// Function to initialize a new book
void init_book(Book* book) {
    book->title[0] = '\0';
    book->author[0] = '\0';
    book->num_pages = 0;
    book->num_words = 0;
    for (int i = 0; i < MAX_WORDS; i++) {
        book->words[i][0] = '\0';
    }
}

// Function to read the book data from a file
bool read_book_data(const char* filename, Book* book) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        return false;
    }

    // Read the book title
    fscanf(file, "Title: %s\n", book->title);

    // Read the book author
    fscanf(file, "Author: %s\n", book->author);

    // Read the number of pages
    fscanf(file, "Pages: %d\n", &book->num_pages);

    // Read the number of words
    fscanf(file, "Words: %d\n", &book->num_words);

    // Read the words
    for (int i = 0; i < book->num_words; i++) {
        fscanf(file, "Word %d: %s\n", &i, book->words[i]);
    }

    fclose(file);
    return true;
}

// Function to print the book data
void print_book(const Book* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Pages: %d\n", book->num_pages);
    printf("Words: %d\n", book->num_words);
    for (int i = 0; i < book->num_words; i++) {
        printf("Word %d: %s\n", i, book->words[i]);
    }
}

// Main function
int main() {
    Book book;
    init_book(&book);

    if (read_book_data("book.txt", &book)) {
        print_book(&book);
    } else {
        printf("Error reading book data.\n");
    }

    return 0;
}