//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct csv_reader {
    FILE *fp;
    char *line;
    size_t line_len;
    char *field;
    size_t field_len;
    int field_count;
};

struct csv_reader *csv_reader_new(FILE *fp) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    if (reader == NULL) {
        return NULL;
    }
    reader->fp = fp;
    reader->line = NULL;
    reader->line_len = 0;
    reader->field = NULL;
    reader->field_len = 0;
    reader->field_count = 0;
    return reader;
}

void csv_reader_free(struct csv_reader *reader) {
    if (reader->line != NULL) {
        free(reader->line);
    }
    if (reader->field != NULL) {
        free(reader->field);
    }
    free(reader);
}

int csv_reader_next_line(struct csv_reader *reader) {
    if (getline(&reader->line, &reader->line_len, reader->fp) == -1) {
        return 0;
    }
    return 1;
}

int csv_reader_next_field(struct csv_reader *reader) {
    if (reader->field != NULL) {
        free(reader->field);
    }
    reader->field = NULL;
    reader->field_len = 0;
    while (*reader->line != '\0' && *reader->line != '\n' && *reader->line != ',') {
        reader->field_len++;
        reader->line++;
    }
    if (reader->field_len == 0) {
        return 0;
    }
    reader->field = malloc(reader->field_len + 1);
    if (reader->field == NULL) {
        return 0;
    }
    memcpy(reader->field, reader->line - reader->field_len, reader->field_len);
    reader->field[reader->field_len] = '\0';
    if (*reader->line == ',') {
        reader->line++;
    }
    reader->field_count++;
    return 1;
}

int main() {
    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }
    struct csv_reader *reader = csv_reader_new(fp);
    if (reader == NULL) {
        perror("malloc");
        fclose(fp);
        return EXIT_FAILURE;
    }
    while (csv_reader_next_line(reader)) {
        while (csv_reader_next_field(reader)) {
            printf("%s", reader->field);
            if (reader->field_count < 3) {
                printf(",");
            }
        }
        printf("\n");
        reader->field_count = 0;
    }
    csv_reader_free(reader);
    fclose(fp);
    return EXIT_SUCCESS;
}