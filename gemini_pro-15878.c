//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

struct csv_reader {
    FILE *fp;
    char *line_buffer;
    size_t line_buffer_size;
    char **fields;
    int num_fields;
};

struct csv_reader *csv_reader_open(const char *filename) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    if (!reader) {
        return NULL;
    }

    reader->fp = fopen(filename, "r");
    if (!reader->fp) {
        free(reader);
        return NULL;
    }

    reader->line_buffer = NULL;
    reader->line_buffer_size = 0;
    reader->fields = NULL;
    reader->num_fields = 0;

    return reader;
}

void csv_reader_close(struct csv_reader *reader) {
    if (reader->fp) {
        fclose(reader->fp);
    }

    if (reader->line_buffer) {
        free(reader->line_buffer);
    }

    if (reader->fields) {
        for (int i = 0; i < reader->num_fields; i++) {
            free(reader->fields[i]);
        }
        free(reader->fields);
    }

    free(reader);
}

int csv_reader_read_line(struct csv_reader *reader) {
    if (!reader->fp) {
        return -1;
    }

    if (!reader->line_buffer) {
        reader->line_buffer_size = MAX_LINE_LENGTH;
        reader->line_buffer = malloc(reader->line_buffer_size);
        if (!reader->line_buffer) {
            return -1;
        }
    }

    char *line = fgets(reader->line_buffer, reader->line_buffer_size, reader->fp);
    if (!line) {
        return -1;
    }

    return 0;
}

int csv_reader_parse_line(struct csv_reader *reader) {
    reader->num_fields = 0;

    char *field = strtok(reader->line_buffer, ",");
    while (field) {
        if (reader->num_fields >= MAX_NUM_FIELDS) {
            return -1;
        }

        if (!reader->fields) {
            reader->fields = malloc(sizeof(char *) * MAX_NUM_FIELDS);
            if (!reader->fields) {
                return -1;
            }
        }

        reader->fields[reader->num_fields] = strdup(field);
        if (!reader->fields[reader->num_fields]) {
            return -1;
        }

        reader->num_fields++;

        field = strtok(NULL, ",");
    }

    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    struct csv_reader *reader = csv_reader_open(argv[1]);
    if (!reader) {
        fprintf(stderr, "Error: could not open file %s\n", argv[1]);
        return 1;
    }

    while (csv_reader_read_line(reader) == 0) {
        if (csv_reader_parse_line(reader) == 0) {
            for (int i = 0; i < reader->num_fields; i++) {
                printf("%s", reader->fields[i]);
                if (i < reader->num_fields - 1) {
                    printf(",");
                }
            }
            printf("\n");
        }
    }

    csv_reader_close(reader);

    return 0;
}