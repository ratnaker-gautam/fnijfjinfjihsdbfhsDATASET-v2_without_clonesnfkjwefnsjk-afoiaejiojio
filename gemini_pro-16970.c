//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *title;
    char *author;
    char *text;
    int num_pages;
} book;

book *read_book(char *filename) {
    FILE *fp = fopen(filename, "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file %s\n", filename);
        return NULL;
    }

    book *b = malloc(sizeof(book));
    if (b == NULL) {
        fprintf(stderr, "Error allocating memory for book\n");
        fclose(fp);
        return NULL;
    }

    char line[1024];
    int line_num = 0;
    while (fgets(line, sizeof(line), fp) != NULL) {
        line_num++;
        if (line_num == 1) {
            b->title = strdup(line);
        } else if (line_num == 2) {
            b->author = strdup(line);
        } else if (line_num == 3) {
            b->text = strdup(line);
        } else if (line_num == 4) {
            b->num_pages = atoi(line);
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

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return EXIT_FAILURE;
    }

    book *b = read_book(argv[1]);
    if (b == NULL) {
        return EXIT_FAILURE;
    }

    printf("Title: %s\n", b->title);
    printf("Author: %s\n", b->author);
    printf("Text: %s\n", b->text);
    printf("Number of pages: %d\n", b->num_pages);

    free_book(b);

    return EXIT_SUCCESS;
}