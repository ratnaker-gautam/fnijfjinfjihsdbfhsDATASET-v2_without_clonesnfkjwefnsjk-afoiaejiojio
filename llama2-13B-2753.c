//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: medieval
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_BOOK_SIZE 10000
#define MAX_CHAPTERS 10

// Structure to store book information
typedef struct {
    char *title;
    char *author;
    char *chapter_list[MAX_CHAPTERS];
} Book;

// Function to read book data from a file
Book read_book(char *filename) {
    Book book;
    char line[100];
    int chapter_num = 0;

    // Open the book file
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not open book file %s\n", filename);
        return book;
    }

    // Read the book title
    fgets(line, 100, file);
    book.title = strtok(line, "\n");

    // Read the book author
    fgets(line, 100, file);
    book.author = strtok(line, "\n");

    // Read the chapter list
    while (fgets(line, 100, file)) {
        book.chapter_list[chapter_num] = strtok(line, "\n");
        chapter_num++;
    }

    // Close the book file
    fclose(file);

    return book;
}

// Function to display the book
void display_book(Book book) {
    printf("Book Title: %s\n", book.title);
    printf("Book Author: %s\n", book.author);

    for (int i = 0; i < MAX_CHAPTERS; i++) {
        printf("Chapter %d: %s\n", i + 1, book.chapter_list[i]);
    }
}

// Function to navigate through the book
void navigate_book(Book book, int chapter_num) {
    if (chapter_num > 0 && chapter_num <= MAX_CHAPTERS) {
        display_book(book);
    } else {
        printf("Error: Chapter number out of range\n");
    }
}

int main() {
    Book book = read_book("example_book.txt");
    navigate_book(book, 2);

    return 0;
}