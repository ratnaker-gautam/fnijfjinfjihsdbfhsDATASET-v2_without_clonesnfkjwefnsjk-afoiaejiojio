//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 10

struct csv_reader {
    FILE *fp;
    char *line;
    size_t line_len;
    size_t line_pos;
    char *fields[MAX_NUM_FIELDS];
    int num_fields;
};

struct csv_reader *csv_reader_init(FILE *fp) {
    struct csv_reader *reader = malloc(sizeof(struct csv_reader));
    if (reader == NULL) {
        return NULL;
    }

    reader->fp = fp;
    reader->line = NULL;
    reader->line_len = 0;
    reader->line_pos = 0;
    reader->num_fields = 0;

    return reader;
}

void csv_reader_free(struct csv_reader *reader) {
    free(reader->line);
    free(reader);
}

int csv_reader_get_line(struct csv_reader *reader) {
    if (reader->line == NULL) {
        reader->line = malloc(MAX_LINE_LENGTH);
        if (reader->line == NULL) {
            return -1;
        }

        reader->line_len = MAX_LINE_LENGTH;
    }

    int c;
    while ((c = fgetc(reader->fp)) != EOF && c != '\n') {
        if (reader->line_pos >= reader->line_len) {
            reader->line = realloc(reader->line, reader->line_len * 2);
            if (reader->line == NULL) {
                return -1;
            }

            reader->line_len *= 2;
        }

        reader->line[reader->line_pos++] = c;
    }

    if (c == EOF && reader->line_pos == 0) {
        return -1;
    }

    reader->line[reader->line_pos] = '\0';
    reader->line_pos = 0;

    return 0;
}

int csv_reader_parse_line(struct csv_reader *reader) {
    reader->num_fields = 0;

    char *field_start = reader->line;
    char *field_end;

    while (1) {
        field_end = strchr(field_start, ',');

        if (field_end == NULL) {
            reader->fields[reader->num_fields++] = field_start;
            break;
        }

        *field_end = '\0';
        reader->fields[reader->num_fields++] = field_start;

        field_start = field_end + 1;
    }

    return 0;
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <csv file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror(argv[1]);
        return 1;
    }

    struct csv_reader *reader = csv_reader_init(fp);
    if (reader == NULL) {
        fprintf(stderr, "Failed to create CSV reader\n");
        return 1;
    }

    while (csv_reader_get_line(reader) == 0) {
        csv_reader_parse_line(reader);

        for (int i = 0; i < reader->num_fields; i++) {
            printf("%s ", reader->fields[i]);
        }

        printf("\n");
    }

    csv_reader_free(reader);
    fclose(fp);

    return 0;
}