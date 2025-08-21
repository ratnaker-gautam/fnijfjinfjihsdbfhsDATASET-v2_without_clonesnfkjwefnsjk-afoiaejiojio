//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct csv_reader {
    FILE *file;
    char *buffer;
    size_t buffer_size;
    size_t buffer_index;
    char delimiter;
} csv_reader;

csv_reader *csv_reader_open(const char *filename, char delimiter) {
    csv_reader *reader = malloc(sizeof(csv_reader));
    if (reader == NULL) {
        return NULL;
    }

    reader->file = fopen(filename, "r");
    if (reader->file == NULL) {
        free(reader);
        return NULL;
    }

    reader->buffer = NULL;
    reader->buffer_size = 0;
    reader->buffer_index = 0;
    reader->delimiter = delimiter;

    return reader;
}

void csv_reader_close(csv_reader *reader) {
    if (reader == NULL) {
        return;
    }

    if (reader->file != NULL) {
        fclose(reader->file);
    }

    if (reader->buffer != NULL) {
        free(reader->buffer);
    }

    free(reader);
}

int csv_reader_has_next(csv_reader *reader) {
    if (reader == NULL) {
        return 0;
    }

    if (reader->buffer_index < reader->buffer_size) {
        return 1;
    }

    size_t bytes_read = fread(reader->buffer, 1, reader->buffer_size, reader->file);
    if (bytes_read == 0) {
        return 0;
    }

    reader->buffer_index = 0;
    reader->buffer_size = bytes_read;

    return 1;
}

char *csv_reader_next(csv_reader *reader) {
    if (reader == NULL || !csv_reader_has_next(reader)) {
        return NULL;
    }

    char *start = reader->buffer + reader->buffer_index;
    char *end = strchr(start, reader->delimiter);
    if (end == NULL) {
        end = reader->buffer + reader->buffer_size - 1;
    }

    reader->buffer_index = end - reader->buffer + 1;

    *end = '\0';

    return start;
}

int main() {
    csv_reader *reader = csv_reader_open("data.csv", ',');
    if (reader == NULL) {
        fprintf(stderr, "Error opening file\n");
        return EXIT_FAILURE;
    }

    while (csv_reader_has_next(reader)) {
        char *field = csv_reader_next(reader);
        if (field == NULL) {
            fprintf(stderr, "Error reading field\n");
            csv_reader_close(reader);
            return EXIT_FAILURE;
        }

        printf("%s\n", field);
    }

    csv_reader_close(reader);

    return EXIT_SUCCESS;
}