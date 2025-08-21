//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *title;
    char *author;
    int pages;
    char *text;
} Book;

Book *load_book(const char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    Book *book = malloc(sizeof(Book));
    if (book == NULL) {
        fclose(fp);
        return NULL;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "Title: ", 7) == 0) {
            book->title = strdup(line + 7);
        } else if (strncmp(line, "Author: ", 8) == 0) {
            book->author = strdup(line + 8);
        } else if (strncmp(line, "Pages: ", 7) == 0) {
            book->pages = atoi(line + 7);
        } else if (strncmp(line, "Text: ", 6) == 0) {
            book->text = strdup(line + 6);
        }
    }

    fclose(fp);
    return book;
}

void free_book(Book *book) {
    if (book == NULL) {
        return;
    }

    free(book->title);
    free(book->author);
    free(book->text);
    free(book);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    Book *book = load_book(argv[1]);
    if (book == NULL) {
        printf("Error: could not load book '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("Pages: %d\n", book->pages);
    printf("Text:\n%s\n", book->text);

    free_book(book);
    return EXIT_SUCCESS;
}