//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

struct book {
    char *title;
    char *author;
    int num_pages;
    char *content;
};

struct book *load_book(const char *filename) {
    FILE *f = fopen(filename, "r");
    if (f == NULL) {
        return NULL;
    }

    struct book *book = malloc(sizeof(struct book));
    if (book == NULL) {
        fclose(f);
        return NULL;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, f)) {
        if (strncmp(line, "Title: ", 7) == 0) {
            book->title = strdup(line + 7);
        } else if (strncmp(line, "Author: ", 8) == 0) {
            book->author = strdup(line + 8);
        } else if (strncmp(line, "NumPages: ", 10) == 0) {
            book->num_pages = atoi(line + 10);
        } else if (strncmp(line, "Content: ", 9) == 0) {
            book->content = strdup(line + 9);
        }
    }

    fclose(f);

    return book;
}

void free_book(struct book *book) {
    free(book->title);
    free(book->author);
    free(book->content);
    free(book);
}

void print_book(struct book *book) {
    printf("Title: %s\n", book->title);
    printf("Author: %s\n", book->author);
    printf("NumPages: %d\n", book->num_pages);
    printf("Content: %s\n", book->content);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    struct book *book = load_book(argv[1]);
    if (book == NULL) {
        fprintf(stderr, "Error loading book '%s'\n", argv[1]);
        return EXIT_FAILURE;
    }

    print_book(book);

    free_book(book);

    return EXIT_SUCCESS;
}