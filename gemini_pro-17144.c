//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

struct book {
    char *title;
    char *author;
    int num_pages;
    char *text;
};

struct book *read_book(char *filename) {
    FILE *fp;
    struct book *book;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    book = malloc(sizeof(struct book));
    if (book == NULL) {
        fclose(fp);
        return NULL;
    }

    book->title = NULL;
    book->author = NULL;
    book->num_pages = 0;
    book->text = NULL;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp) != NULL) {
        if (strncmp(line, "Title:", 6) == 0) {
            book->title = strdup(line + 6);
        } else if (strncmp(line, "Author:", 7) == 0) {
            book->author = strdup(line + 7);
        } else if (strncmp(line, "Num_pages:", 10) == 0) {
            book->num_pages = atoi(line + 10);
        } else if (strncmp(line, "Text:", 5) == 0) {
            book->text = strdup(line + 5);
        }
    }

    fclose(fp);

    return book;
}

void free_book(struct book *book) {
    if (book->title != NULL) {
        free(book->title);
    }
    if (book->author != NULL) {
        free(book->author);
    }
    if (book->text != NULL) {
        free(book->text);
    }
    free(book);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct book *book = read_book(argv[1]);
    if (book == NULL) {
        fprintf(stderr, "Error: could not read book\n");
        return EXIT_FAILURE;
    }

    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Num_pages: %d\n", book->num_pages);
    printf("Text:\n%s\n", book->text);

    free_book(book);

    return EXIT_SUCCESS;
}