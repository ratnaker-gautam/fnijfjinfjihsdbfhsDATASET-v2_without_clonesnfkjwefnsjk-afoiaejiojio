//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_BOOK_TITLE_LENGTH 100
#define MAX_BOOK_AUTHOR_LENGTH 50
#define MAX_BOOK_TEXT_LENGTH 1000000

// Book structure
typedef struct {
    char title[MAX_BOOK_TITLE_LENGTH];
    char author[MAX_BOOK_AUTHOR_LENGTH];
    char text[MAX_BOOK_TEXT_LENGTH];
} Book;

// Function to read a book from a file
bool readBook(const char* filename, Book* book) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return false;
    }

    char line[MAX_BOOK_TEXT_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        strcat(book->text, line);
    }

    fclose(file);
    return true;
}

// Function to print a book
void printBook(const Book* book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Text:\n%s\n", book->text);
}

// Main function
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <book_file>\n", argv[0]);
        return 1;
    }

    Book book;
    if (!readBook(argv[1], &book)) {
        return 1;
    }

    printBook(&book);
    return 0;
}