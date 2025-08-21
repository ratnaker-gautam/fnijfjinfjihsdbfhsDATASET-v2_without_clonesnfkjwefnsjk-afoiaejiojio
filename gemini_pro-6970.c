//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 1024
#define MAX_LINES 1000

typedef struct {
    char *lines[MAX_LINES];
    int num_lines;
} book_t;

book_t *book_load(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return NULL;
    }

    book_t *book = malloc(sizeof(book_t));
    if (book == NULL) {
        fclose(file);
        return NULL;
    }

    book->num_lines = 0;

    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, file) != NULL) {
        book->lines[book->num_lines] = strdup(buffer);
        book->num_lines++;
    }

    fclose(file);

    return book;
}

void book_free(book_t *book) {
    for (int i = 0; i < book->num_lines; i++) {
        free(book->lines[i]);
    }

    free(book);
}

void book_print(book_t *book) {
    for (int i = 0; i < book->num_lines; i++) {
        printf("%s", book->lines[i]);
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    book_t *book = book_load(argv[1]);
    if (book == NULL) {
        printf("Error: could not load book\n");
        return 1;
    }

    book_print(book);

    book_free(book);

    return 0;
}