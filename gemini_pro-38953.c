//GEMINI-pro DATASET v1.0 Category: Building a CSV Reader ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *data;
    int len;
} CSV_FIELD;

typedef struct {
    int num_fields;
    CSV_FIELD *fields;
} CSV_RECORD;

typedef struct {
    FILE *fp;
    char *line;
    int line_len;
    int line_pos;
    char delim;
} CSV_READER;

CSV_READER *csv_reader_new(FILE *fp, char delim) {
    CSV_READER *reader = malloc(sizeof(CSV_READER));
    reader->fp = fp;
    reader->line = NULL;
    reader->line_len = 0;
    reader->line_pos = 0;
    reader->delim = delim;
    return reader;
}

void csv_reader_free(CSV_READER *reader) {
    if (reader->line) free(reader->line);
    free(reader);
}

int csv_reader_getline(CSV_READER *reader) {
    if (!reader->line) {
        reader->line = malloc(1024);
        reader->line_len = 1024;
    }

    int c;
    while ((c = fgetc(reader->fp)) != EOF) {
        if (c == '\n') break;
        if (reader->line_len <= reader->line_pos + 1) {
            reader->line_len *= 2;
            reader->line = realloc(reader->line, reader->line_len);
        }
        reader->line[reader->line_pos++] = c;
    }

    return reader->line_pos;
}

int csv_reader_parse_field(CSV_READER *reader, CSV_FIELD *field) {
    field->len = 0;
    field->data = NULL;

    while (reader->line_pos < reader->line_len) {
        char c = reader->line[reader->line_pos++];
        if (c == reader->delim) break;
        if (field->len == 0) {
            field->data = malloc(1024);
            field->len = 1024;
        }
        if (field->len <= field->len + 1) {
            field->len *= 2;
            field->data = realloc(field->data, field->len);
        }
        field->data[field->len++] = c;
    }

    return field->len;
}

CSV_RECORD *csv_reader_next(CSV_READER *reader) {
    if (csv_reader_getline(reader) == 0) return NULL;

    CSV_RECORD *record = malloc(sizeof(CSV_RECORD));
    record->num_fields = 0;
    record->fields = NULL;

    CSV_FIELD field;
    while (csv_reader_parse_field(reader, &field) > 0) {
        if (record->num_fields == 0) {
            record->fields = malloc(1024 * sizeof(CSV_FIELD));
            record->num_fields = 1024;
        }
        if (record->num_fields <= record->num_fields + 1) {
            record->num_fields *= 2;
            record->fields = realloc(record->fields, record->num_fields * sizeof(CSV_FIELD));
        }
        record->fields[record->num_fields++] = field;
    }

    return record;
}

void csv_reader_free_record(CSV_RECORD *record) {
    for (int i = 0; i < record->num_fields; i++) {
        free(record->fields[i].data);
    }
    free(record->fields);
    free(record);
}

int main() {
    FILE *fp = fopen("data.csv", "r");
    CSV_READER *reader = csv_reader_new(fp, ',');

    CSV_RECORD *record;
    while ((record = csv_reader_next(reader)) != NULL) {
        for (int i = 0; i < record->num_fields; i++) {
            printf("%s ", record->fields[i].data);
        }
        printf("\n");
        csv_reader_free_record(record);
    }

    csv_reader_free(reader);
    fclose(fp);

    return 0;
}