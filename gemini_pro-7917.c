//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *title;
    char *author;
    int num_pages;
    char *text;
} book;

book *load_book(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        return NULL;
    }

    book *b = malloc(sizeof(book));
    if (b == NULL) {
        fclose(fp);
        return NULL;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "Title: ", 7) == 0) {
            b->title = strdup(line + 7);
        } else if (strncmp(line, "Author: ", 8) == 0) {
            b->author = strdup(line + 8);
        } else if (strncmp(line, "Num Pages: ", 11) == 0) {
            b->num_pages = atoi(line + 11);
        } else if (strncmp(line, "Text: ", 6) == 0) {
            b->text = strdup(line + 6);
        }
    }

    fclose(fp);

    return b;
}

void free_book(book *b) {
    free(b->title);
    free(b->author);
    free(b->text);
    free(b);
}

void print_book(book *b) {
    printf("Title: %s\n", b->title);
    printf("Author: %s\n", b->author);
    printf("Num Pages: %d\n", b->num_pages);
    printf("Text: %s\n", b->text);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    book *b = load_book(argv[1]);
    if (b == NULL) {
        fprintf(stderr, "Error loading book: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    print_book(b);

    free_book(b);

    return EXIT_SUCCESS;
}