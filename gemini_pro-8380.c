//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

struct csv_reader {
    FILE *file;
    char *line;
    size_t line_length;
    char **fields;
    size_t num_fields;
};

struct csv_reader *csv_reader_new(FILE *file) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    if (reader == NULL) {
        return NULL;
    }

    reader->file = file;
    reader->line = NULL;
    reader->line_length = 0;
    reader->fields = NULL;
    reader->num_fields = 0;

    return reader;
}

void csv_reader_free(struct csv_reader *reader) {
    if (reader == NULL) {
        return;
    }

    if (reader->line != NULL) {
        free(reader->line);
    }

    if (reader->fields != NULL) {
        for (size_t i = 0; i < reader->num_fields; i++) {
            free(reader->fields[i]);
        }
        free(reader->fields);
    }

    free(reader);
}

int csv_reader_next_line(struct csv_reader *reader) {
    if (reader == NULL) {
        return -1;
    }

    if (reader->line != NULL) {
        free(reader->line);
    }

    reader->line = NULL;
    reader->line_length = 0;

    char *line = NULL;
    size_t line_length = 0;
    ssize_t bytes_read = getline(&line, &line_length, reader->file);
    if (bytes_read == -1) {
        return -1;
    }

    reader->line = line;
    reader->line_length = line_length;

    return 0;
}

int csv_reader_parse_line(struct csv_reader *reader) {
    if (reader == NULL) {
        return -1;
    }

    if (reader->line == NULL) {
        return -1;
    }

    if (reader->fields != NULL) {
        for (size_t i = 0; i < reader->num_fields; i++) {
            free(reader->fields[i]);
        }
        free(reader->fields);
    }

    reader->fields = NULL;
    reader->num_fields = 0;

    char *line = reader->line;
    char *field = strtok(line, ",");
    while (field != NULL) {
        reader->num_fields++;
        reader->fields = realloc(reader->fields, reader->num_fields * sizeof(char *));
        reader->fields[reader->num_fields - 1] = strdup(field);
        field = strtok(NULL, ",");
    }

    return 0;
}

int main(void) {
    FILE *file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("fopen");
        return EXIT_FAILURE;
    }

    struct csv_reader *reader = csv_reader_new(file);
    if (reader == NULL) {
        perror("csv_reader_new");
        return EXIT_FAILURE;
    }

    while (csv_reader_next_line(reader) == 0) {
        csv_reader_parse_line(reader);

        for (size_t i = 0; i < reader->num_fields; i++) {
            printf("%s ", reader->fields[i]);
        }
        printf("\n");
    }

    csv_reader_free(reader);
    fclose(file);

    return EXIT_SUCCESS;
}