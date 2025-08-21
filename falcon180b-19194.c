//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BOOK_SIZE 1000000 // Maximum size of a book in bytes
#define MAX_LINES 1000000 // Maximum number of lines in a book
#define MAX_LINE_LENGTH 1000 // Maximum length of a line in characters

typedef struct {
    char *lines[MAX_LINES];
    int num_lines;
} Book;

void load_book(Book *book, FILE *file) {
    char line[MAX_LINE_LENGTH];
    int num_lines = 0;

    while (fgets(line, MAX_LINE_LENGTH, file)) {
        if (num_lines >= MAX_LINES) {
            printf("Error: Book too large\n");
            exit(1);
        }
        book->lines[num_lines++] = strdup(line);
    }

    book->num_lines = num_lines;
}

void print_book(Book *book) {
    for (int i = 0; i < book->num_lines; i++) {
        printf("%s\n", book->lines[i]);
    }
}

int main() {
    Book book;
    FILE *file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error: Failed to open file\n");
        exit(1);
    }

    load_book(&book, file);
    print_book(&book);

    for (int i = 0; i < book.num_lines; i++) {
        free(book.lines[i]);
    }

    fclose(file);
    return 0;
}