//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *filename;
    FILE *fp;
    char *buffer;
    int buffer_size;
    int buffer_index;
} book_t;

book_t *book_open(char *filename) {
    book_t *book = malloc(sizeof(book_t));
    book->filename = strdup(filename);
    book->fp = fopen(filename, "r");
    if (book->fp == NULL) {
        free(book);
        return NULL;
    }
    book->buffer = malloc(MAX_LINE_LENGTH);
    book->buffer_size = MAX_LINE_LENGTH;
    book->buffer_index = 0;
    return book;
}

void book_close(book_t *book) {
    fclose(book->fp);
    free(book->buffer);
    free(book->filename);
    free(book);
}

char *book_read_line(book_t *book) {
    if (book->buffer_index >= book->buffer_size) {
        book->buffer_size *= 2;
        book->buffer = realloc(book->buffer, book->buffer_size);
    }
    char *line = fgets(book->buffer + book->buffer_index, book->buffer_size - book->buffer_index, book->fp);
    if (line == NULL) {
        return NULL;
    }
    book->buffer_index += strlen(line);
    return book->buffer;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }
    book_t *book = book_open(argv[1]);
    if (book == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }
    char *line;
    while ((line = book_read_line(book)) != NULL) {
        printf("%s", line);
    }
    book_close(book);
    return 0;
}