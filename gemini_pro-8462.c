//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1000
#define MAX_LINE_LENGTH 1000

// A book is a collection of lines.
struct Book {
    int num_lines;
    char lines[MAX_LINES][MAX_LINE_LENGTH];
};

// Read a book from a file.
struct Book read_book(char *filename) {
    // Open the file.
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        exit(1);
    }

    // Read the lines of the book.
    struct Book book;
    book.num_lines = 0;
    while (fgets(book.lines[book.num_lines], MAX_LINE_LENGTH, file) != NULL) {
        book.num_lines++;
    }

    // Close the file.
    fclose(file);

    return book;
}

// Print a book to the console.
void print_book(struct Book book) {
    for (int i = 0; i < book.num_lines; i++) {
        printf("%s", book.lines[i]);
    }
}

// Search for a word in a book.
int search_book(struct Book book, char *word) {
    for (int i = 0; i < book.num_lines; i++) {
        if (strstr(book.lines[i], word) != NULL) {
            return i;
        }
    }

    return -1;
}

// Main function.
int main(int argc, char *argv[]) {
    // Check if the user provided a filename.
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    // Read the book from the file.
    struct Book book = read_book(argv[1]);

    // Print the book to the console.
    print_book(book);

    // Search for a word in the book.
    char *word = "the";
    int line_number = search_book(book, word);
    if (line_number == -1) {
        printf("The word '%s' was not found in the book.\n", word);
    } else {
        printf("The word '%s' was found on line %d.\n", word, line_number + 1);
    }

    return 0;
}