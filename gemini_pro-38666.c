//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct csv_reader {
    FILE *file;
    char *line;
    size_t line_size;
    char **fields;
    size_t num_fields;
} csv_reader;

csv_reader *csv_reader_create(FILE *file) {
    csv_reader *reader = malloc(sizeof(csv_reader));
    if (!reader) {
        return NULL;
    }

    reader->file = file;
    reader->line = NULL;
    reader->line_size = 0;
    reader->fields = NULL;
    reader->num_fields = 0;

    return reader;
}

void csv_reader_destroy(csv_reader *reader) {
    if (!reader) {
        return;
    }

    free(reader->line);
    free(reader->fields);
    free(reader);
}

int csv_reader_next(csv_reader *reader) {
    if (!reader) {
        return -1;
    }

    if (getline(&reader->line, &reader->line_size, reader->file) == -1) {
        return 0;
    }

    reader->num_fields = 0;
    char *field = strtok(reader->line, ",");
    while (field) {
        reader->fields = realloc(reader->fields, (reader->num_fields + 1) * sizeof(char *));
        reader->fields[reader->num_fields++] = field;
        field = strtok(NULL, ",");
    }

    return reader->num_fields;
}

int main() {
    FILE *file = fopen("data.csv", "r");
    if (!file) {
        return 1;
    }

    csv_reader *reader = csv_reader_create(file);
    if (!reader) {
        fclose(file);
        return 1;
    }

    while (csv_reader_next(reader)) {
        for (size_t i = 0; i < reader->num_fields; i++) {
            printf("%s\n", reader->fields[i]);
        }
        printf("\n");
    }

    csv_reader_destroy(reader);
    fclose(file);

    return 0;
}