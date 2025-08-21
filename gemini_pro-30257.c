//GEMINI-pro DATASET v1.0 Category: Ebook reader ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_BUFFER_SIZE 1024
#define MAX_LINE_SIZE 1024

typedef struct {
    char *buffer;
    int buffer_size;
    int buffer_index;
} Buffer;

typedef struct {
    Buffer *buffer;
    int line_number;
    int column_number;
} Cursor;

typedef struct {
    FILE *file;
    Cursor cursor;
} EBook;

EBook *ebook_open(const char *filename) {
    EBook *ebook = malloc(sizeof(EBook));
    if (ebook == NULL) {
        return NULL;
    }

    ebook->file = fopen(filename, "r");
    if (ebook->file == NULL) {
        free(ebook);
        return NULL;
    }

    ebook->cursor.buffer = malloc(sizeof(Buffer));
    if (ebook->cursor.buffer == NULL) {
        fclose(ebook->file);
        free(ebook);
        return NULL;
    }

    ebook->cursor.buffer->buffer = malloc(MAX_BUFFER_SIZE);
    if (ebook->cursor.buffer->buffer == NULL) {
        free(ebook->cursor.buffer);
        fclose(ebook->file);
        free(ebook);
        return NULL;
    }

    ebook->cursor.buffer->buffer_size = MAX_BUFFER_SIZE;
    ebook->cursor.buffer->buffer_index = 0;

    ebook->cursor.line_number = 1;
    ebook->cursor.column_number = 1;

    return ebook;
}

void ebook_close(EBook *ebook) {
    free(ebook->cursor.buffer->buffer);
    free(ebook->cursor.buffer);
    fclose(ebook->file);
    free(ebook);
}

int ebook_read_line(EBook *ebook) {
    int c;

    while ((c = fgetc(ebook->file)) != EOF) {
        if (c == '\n') {
            ebook->cursor.line_number++;
            ebook->cursor.column_number = 1;
            return 1;
        }

        if (ebook->cursor.buffer->buffer_index >= ebook->cursor.buffer->buffer_size) {
            ebook->cursor.buffer->buffer = realloc(ebook->cursor.buffer->buffer, ebook->cursor.buffer->buffer_size * 2);
            if (ebook->cursor.buffer->buffer == NULL) {
                return -1;
            }
            ebook->cursor.buffer->buffer_size *= 2;
        }

        ebook->cursor.buffer->buffer[ebook->cursor.buffer->buffer_index++] = c;
        ebook->cursor.column_number++;
    }

    return 0;
}

int ebook_eof(EBook *ebook) {
    return feof(ebook->file);
}

int main(int argc, char **argv) {
    EBook *ebook;
    int c;

    if (argc != 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    ebook = ebook_open(argv[1]);
    if (ebook == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (!ebook_eof(ebook)) {
        c = fgetc(ebook->file);
        if (c == EOF) {
            break;
        }
        putchar(c);
    }

    ebook_close(ebook);

    return 0;
}