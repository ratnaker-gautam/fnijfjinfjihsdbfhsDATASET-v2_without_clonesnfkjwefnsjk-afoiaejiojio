//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *title;
    char *author;
    char *text;
    int num_lines;
} Book;

Book *read_book(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char line[1024];
    int num_lines = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        num_lines++;
    }
    fclose(fp);

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    char *title = malloc(1024);
    char *author = malloc(1024);
    char *text = malloc(1024 * num_lines);
    int i = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (i == 0) {
            strcpy(title, line);
        } else if (i == 1) {
            strcpy(author, line);
        } else {
            strcat(text, line);
        }
        i++;
    }
    fclose(fp);

    Book *book = malloc(sizeof(Book));
    book->title = title;
    book->author = author;
    book->text = text;
    book->num_lines = num_lines;
    return book;
}

void print_book(Book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Text:\n");
    for (int i = 0; i < book->num_lines; i++) {
        printf("%s", book->text + (i * 1024));
    }
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    Book *book = read_book(argv[1]);
    if (book == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    print_book(book);

    free(book->title);
    free(book->author);
    free(book->text);
    free(book);

    return 0;
}