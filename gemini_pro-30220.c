//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct csv_row {
    char **data;
    int num_fields;
};

struct csv_reader {
    FILE *file;
    char *line_buffer;
    int line_buffer_size;
    int line_number;
};

struct csv_reader *csv_reader_new(FILE *file) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    reader->file = file;
    reader->line_buffer = NULL;
    reader->line_buffer_size = 0;
    reader->line_number = 0;
    return reader;
}

void csv_reader_free(struct csv_reader *reader) {
    if (reader->line_buffer) {
        free(reader->line_buffer);
    }
    free(reader);
}

int csv_reader_getline(struct csv_reader *reader, char **line) {
    int c;
    while ((c = fgetc(reader->file)) != EOF) {
        if (c == '\n') {
            break;
        }
        if (reader->line_buffer_size <= reader->line_number + 1) {
            reader->line_buffer_size *= 2;
            reader->line_buffer = realloc(reader->line_buffer, reader->line_buffer_size);
        }
        reader->line_buffer[reader->line_number++] = c;
    }
    reader->line_buffer[reader->line_number] = '\0';
    *line = reader->line_buffer;
    reader->line_number = 0;
    return c == EOF;
}

struct csv_row *csv_reader_get_row(struct csv_reader *reader) {
    char *line;
    int i, num_fields;
    char **data;

    if (csv_reader_getline(reader, &line)) {
        return NULL;
    }

    num_fields = 0;
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] == ',') {
            num_fields++;
        }
    }
    num_fields++;

    data = malloc(sizeof(char *) * num_fields);
    i = 0;
    num_fields = 0;
    char *start = line;
    char *end = line;
    while (*end != '\0') {
        if (*end == ',') {
            *end = '\0';
            data[num_fields++] = strdup(start);
            start = end + 1;
        }
        end++;
    }
    data[num_fields++] = strdup(start);

    struct csv_row *row = malloc(sizeof(struct csv_row));
    row->data = data;
    row->num_fields = num_fields;
    return row;
}

void csv_reader_free_row(struct csv_row *row) {
    int i;
    for (i = 0; i < row->num_fields; i++) {
        free(row->data[i]);
    }
    free(row->data);
    free(row);
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("fopen");
        return 1;
    }

    struct csv_reader *reader = csv_reader_new(file);

    struct csv_row *row;
    while ((row = csv_reader_get_row(reader))) {
        int i;
        for (i = 0; i < row->num_fields; i++) {
            printf("%s", row->data[i]);
            if (i < row->num_fields - 1) {
                printf(",");
            }
        }
        printf("\n");
        csv_reader_free_row(row);
    }

    csv_reader_free(reader);
    fclose(file);

    return 0;
}