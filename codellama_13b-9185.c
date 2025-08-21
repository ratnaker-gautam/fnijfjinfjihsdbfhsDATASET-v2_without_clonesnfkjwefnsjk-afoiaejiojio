//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CSV_DELIMITER ','
#define CSV_QUOTE '"'

typedef struct {
    char *data;
    size_t length;
} csv_field_t;

typedef struct {
    csv_field_t *fields;
    size_t num_fields;
} csv_row_t;

csv_field_t *parse_csv_field(const char *data, size_t *length) {
    char *field = malloc(strlen(data) + 1);
    size_t field_length = 0;
    char *start = data;

    while (*data != '\0') {
        if (*data == CSV_DELIMITER) {
            memcpy(field, start, data - start);
            field[data - start] = '\0';
            field_length = data - start;
            start = data + 1;
            break;
        }
        data++;
    }

    *length = field_length;
    return field;
}

csv_row_t *parse_csv_row(const char *data, size_t *num_fields) {
    csv_row_t *row = malloc(sizeof(csv_row_t));
    size_t row_length = 0;
    char *start = data;

    while (*data != '\0') {
        if (*data == CSV_DELIMITER) {
            row_length++;
            start = data + 1;
        }
        data++;
    }

    row->fields = malloc(row_length * sizeof(csv_field_t));
    row->num_fields = row_length;

    size_t field_length;
    for (size_t i = 0; i < row_length; i++) {
        row->fields[i].data = parse_csv_field(start, &field_length);
        row->fields[i].length = field_length;
        start += field_length;
    }

    *num_fields = row_length;
    return row;
}

int main(void) {
    const char *data = "1,2,3\n4,5,6\n7,8,9";
    size_t num_rows;
    csv_row_t *rows = parse_csv_row(data, &num_rows);

    for (size_t i = 0; i < num_rows; i++) {
        for (size_t j = 0; j < rows[i].num_fields; j++) {
            printf("%s ", rows[i].fields[j].data);
        }
        printf("\n");
    }

    for (size_t i = 0; i < num_rows; i++) {
        for (size_t j = 0; j < rows[i].num_fields; j++) {
            free(rows[i].fields[j].data);
        }
        free(rows[i].fields);
    }
    free(rows);

    return 0;
}