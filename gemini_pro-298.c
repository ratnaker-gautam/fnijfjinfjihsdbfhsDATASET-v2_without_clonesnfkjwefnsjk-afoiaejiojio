//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct csv_reader {
    FILE *fp;
    char *line;
    size_t line_len;
    size_t line_cap;
    int field_count;
    char **fields;
};

struct csv_reader *csv_reader_new(FILE *fp) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    if (!reader) return NULL;

    reader->fp = fp;
    reader->line = NULL;
    reader->line_len = 0;
    reader->line_cap = 0;
    reader->field_count = 0;
    reader->fields = NULL;

    return reader;
}

void csv_reader_free(struct csv_reader *reader) {
    if (!reader) return;

    if (reader->line) free(reader->line);
    if (reader->fields) {
        for (int i = 0; i < reader->field_count; i++) {
            if (reader->fields[i]) free(reader->fields[i]);
        }
        free(reader->fields);
    }

    free(reader);
}

int csv_reader_next(struct csv_reader *reader) {
    if (!reader) return -1;

    // Read a line from the file
    if (getline(&reader->line, &reader->line_cap, reader->fp) < 0) {
        return -1;
    }

    // Split the line into fields
    reader->field_count = 0;
    char *field = strtok(reader->line, ",");
    while (field) {
        reader->field_count++;
        field = strtok(NULL, ",");
    }

    // Allocate memory for the fields
    reader->fields = malloc(sizeof(char *) * reader->field_count);
    if (!reader->fields) return -1;

    // Copy the fields into the array
    field = strtok(reader->line, ",");
    for (int i = 0; i < reader->field_count; i++) {
        reader->fields[i] = malloc(strlen(field) + 1);
        if (!reader->fields[i]) return -1;
        strcpy(reader->fields[i], field);
        field = strtok(NULL, ",");
    }

    return 0;
}

int main() {
    FILE *fp = fopen("data.csv", "r");
    if (!fp) return -1;

    struct csv_reader *reader = csv_reader_new(fp);
    if (!reader) return -1;

    while (csv_reader_next(reader) == 0) {
        for (int i = 0; i < reader->field_count; i++) {
            printf("%s ", reader->fields[i]);
        }
        printf("\n");
    }

    csv_reader_free(reader);
    fclose(fp);

    return 0;
}