//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct csv_reader {
    FILE *fp;
    char *line;
    size_t line_len;
    char *field;
    size_t field_len;
    int field_count;
} csv_reader;

csv_reader *csv_reader_init(FILE *fp) {
    csv_reader *reader = (csv_reader *)malloc(sizeof(csv_reader));
    if (!reader) {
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

void csv_reader_free(csv_reader *reader) {
    if (!reader) {
        return;
    }

    if (reader->line) {
        free(reader->line);
    }

    if (reader->field) {
        free(reader->field);
    }

    free(reader);
}

int csv_reader_next_line(csv_reader *reader) {
    if (!reader) {
        return -1;
    }

    if (getline(&reader->line, &reader->line_len, reader->fp) == -1) {
        return 0;
    }

    reader->field = reader->line;
    reader->field_len = 0;
    reader->field_count = 0;

    return 1;
}

int csv_reader_next_field(csv_reader *reader) {
    if (!reader) {
        return -1;
    }

    if (reader->field == NULL) {
        return 0;
    }

    while (*reader->field == ' ' || *reader->field == '\t') {
        reader->field++;
    }

    if (*reader->field == '\0') {
        return 0;
    }

    reader->field_len = 0;
    while (*reader->field != ',' && *reader->field != '\0') {
        reader->field++;
        reader->field_len++;
    }

    reader->field[reader->field_len] = '\0';

    reader->field_count++;

    if (*reader->field == ',') {
        reader->field++;
    }

    return 1;
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    csv_reader *reader = csv_reader_init(fp);
    if (!reader) {
        perror("csv_reader_init");
        fclose(fp);
        return EXIT_FAILURE;
    }

    while (csv_reader_next_line(reader)) {
        while (csv_reader_next_field(reader)) {
            printf("%s ", reader->field);
        }

        printf("\n");
    }

    csv_reader_free(reader);
    fclose(fp);

    return EXIT_SUCCESS;
}