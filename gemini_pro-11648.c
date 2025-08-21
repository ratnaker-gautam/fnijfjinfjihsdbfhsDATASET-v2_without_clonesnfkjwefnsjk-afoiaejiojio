//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct csv_row {
    char **data;
    size_t size;
};

struct csv_reader {
    FILE *fp;
    size_t row_count;
    size_t column_count;
    struct csv_row *rows;
};

struct csv_reader *csv_reader_create(FILE *fp) {
    struct csv_reader *reader = malloc(sizeof(*reader));
    if (!reader) {
        return NULL;
    }

    reader->fp = fp;
    reader->row_count = 0;
    reader->column_count = 0;
    reader->rows = NULL;

    return reader;
}

void csv_reader_destroy(struct csv_reader *reader) {
    if (!reader) {
        return;
    }

    for (size_t i = 0; i < reader->row_count; i++) {
        free(reader->rows[i].data);
    }
    free(reader->rows);
    fclose(reader->fp);
    free(reader);
}

int csv_reader_next(struct csv_reader *reader) {
    if (!reader) {
        return 0;
    }

    char line[4096];
    if (!fgets(line, sizeof(line), reader->fp)) {
        return 0;
    }

    char *token = strtok(line, ",");
    if (!token) {
        return 0;
    }

    reader->column_count = 0;
    while (token) {
        reader->column_count++;
        token = strtok(NULL, ",");
    }

    reader->row_count++;
    reader->rows = realloc(reader->rows, sizeof(*reader->rows) * reader->row_count);
    struct csv_row *row = &reader->rows[reader->row_count - 1];
    row->data = malloc(sizeof(*row->data) * reader->column_count);
    row->size = reader->column_count;

    token = strtok(line, ",");
    for (size_t i = 0; i < reader->column_count; i++) {
        row->data[i] = strdup(token);
        token = strtok(NULL, ",");
    }

    return 1;
}

char *csv_reader_get(struct csv_reader *reader, size_t row, size_t column) {
    if (!reader || row >= reader->row_count || column >= reader->column_count) {
        return NULL;
    }

    return reader->rows[row].data[column];
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        return 1;
    }

    struct csv_reader *reader = csv_reader_create(fp);
    if (!reader) {
        perror("csv_reader_create");
        fclose(fp);
        return 1;
    }

    while (csv_reader_next(reader)) {
        for (size_t i = 0; i < reader->column_count; i++) {
            printf("%s ", csv_reader_get(reader, 0, i));
        }
        printf("\n");
    }

    csv_reader_destroy(reader);
    fclose(fp);

    return 0;
}