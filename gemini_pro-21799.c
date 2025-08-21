//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 100

typedef struct csv_reader {
    FILE *fp;
    char *line_buffer;
    size_t line_buffer_size;
    char **fields;
    size_t num_fields;
    size_t max_num_fields;
} csv_reader;

csv_reader *csv_reader_open(const char *filename) {
    csv_reader *reader = malloc(sizeof(csv_reader));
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
    reader->max_num_fields = MAX_NUM_FIELDS;

    return reader;
}

void csv_reader_close(csv_reader *reader) {
    if (!reader) {
        return;
    }

    if (reader->fp) {
        fclose(reader->fp);
    }

    if (reader->line_buffer) {
        free(reader->line_buffer);
    }

    if (reader->fields) {
        for (size_t i = 0; i < reader->max_num_fields; i++) {
            if (reader->fields[i]) {
                free(reader->fields[i]);
            }
        }
        free(reader->fields);
    }

    free(reader);
}

int csv_reader_read_line(csv_reader *reader) {
    if (!reader) {
        return -1;
    }

    if (reader->line_buffer_size == 0) {
        reader->line_buffer_size = MAX_LINE_LENGTH;
        reader->line_buffer = malloc(reader->line_buffer_size);
        if (!reader->line_buffer) {
            return -1;
        }
    }

    while (1) {
        char *line = fgets(reader->line_buffer, reader->line_buffer_size, reader->fp);
        if (!line) {
            return -1;
        }

        if (line[strlen(line) - 1] == '\n') {
            line[strlen(line) - 1] = '\0';
            return 0;
        }

        reader->line_buffer_size *= 2;
        reader->line_buffer = realloc(reader->line_buffer, reader->line_buffer_size);
        if (!reader->line_buffer) {
            return -1;
        }
    }
}

int csv_reader_parse_line(csv_reader *reader) {
    if (!reader) {
        return -1;
    }

    if (!reader->line_buffer) {
        return -1;
    }

    if (reader->fields == NULL) {
        reader->fields = malloc(reader->max_num_fields * sizeof(char *));
        if (!reader->fields) {
            return -1;
        }
    }

    reader->num_fields = 0;
    char *field = strtok(reader->line_buffer, ",");
    while (field) {
        if (reader->num_fields == reader->max_num_fields) {
            reader->max_num_fields *= 2;
            reader->fields = realloc(reader->fields, reader->max_num_fields * sizeof(char *));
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

void csv_reader_print_line(csv_reader *reader) {
    if (!reader) {
        return;
    }

    if (!reader->fields) {
        return;
    }

    for (size_t i = 0; i < reader->num_fields; i++) {
        printf("%s", reader->fields[i]);
        if (i < reader->num_fields - 1) {
            printf(",");
        }
    }

    printf("\n");
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return EXIT_FAILURE;
    }

    csv_reader *reader = csv_reader_open(argv[1]);
    if (!reader) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    int line_num = 0;
    while (csv_reader_read_line(reader) == 0) {
        line_num++;
        csv_reader_parse_line(reader);
        printf("Line %d: ", line_num);
        csv_reader_print_line(reader);
    }

    csv_reader_close(reader);

    return EXIT_SUCCESS;
}