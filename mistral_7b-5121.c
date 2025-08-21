//MISTRAL-7B DATASET v1.0 Category: Ebook reader ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINES 100
#define MAX_CHARS 1024

typedef struct {
    char title[50];
    char author[50];
    char **lines;
    int num_lines;
} CEbook;

void read_file(CEbook *book, char *filename) {
    FILE *file = fopen(filename, "r");
    char line[MAX_CHARS];
    int i = 0;
    if (file != NULL) {
        while (fgets(line, MAX_CHARS, file) != NULL) {
            if (i >= book->num_lines) {
                book->lines = realloc(book->lines, sizeof(char *) * (book->num_lines + 1));
            }
            book->lines[i] = strdup(line);
            i++;
            book->num_lines++;
        }
        fclose(file);
    }
}

void display_book(CEbook book) {
    printf("Title: %s\n", book.title);
    printf("Author: %s\n", book.author);
    printf("Number of lines: %d\n", book.num_lines);
    for (int i = 0; i < book.num_lines; i++) {
        printf("%s", book.lines[i]);
    }
}

int main() {
    CEbook my_book;
    strcpy(my_book.title, "Innovative CEbook Reader");
    strcpy(my_book.author, "Your Name");

    read_file(&my_book, "example.txt");
    display_book(my_book);

    for (int i = 0; i < my_book.num_lines; i++) {
        free(my_book.lines[i]);
    }
    free(my_book.lines);

    return 0;
}