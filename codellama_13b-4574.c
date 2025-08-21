//Code Llama-13B DATASET v1.0 Category: Building a CSV Reader ; Style: mind-bending
/*
 * Building a CSV Reader in a mind-bending style
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define CSV_MAX_LINE_LENGTH 1024
#define CSV_MAX_FIELD_LENGTH 256

typedef struct {
    char field[CSV_MAX_FIELD_LENGTH];
} csv_field_t;

typedef struct {
    csv_field_t fields[CSV_MAX_FIELD_LENGTH];
    int num_fields;
} csv_record_t;

void read_csv_record(csv_record_t *record, FILE *fp) {
    char line[CSV_MAX_LINE_LENGTH];
    char *field_start;
    char *field_end;
    int field_len;
    int field_index;

    if (fgets(line, CSV_MAX_LINE_LENGTH, fp) == NULL) {
        return;
    }

    field_start = line;
    field_end = strchr(field_start, ',');
    field_len = field_end - field_start;
    strncpy(record->fields[0].field, field_start, field_len);
    record->fields[0].field[field_len] = '\0';

    for (field_index = 1; field_index < CSV_MAX_FIELD_LENGTH; field_index++) {
        field_start = field_end + 1;
        field_end = strchr(field_start, ',');
        if (field_end == NULL) {
            field_len = strlen(field_start);
        } else {
            field_len = field_end - field_start;
        }
        strncpy(record->fields[field_index].field, field_start, field_len);
        record->fields[field_index].field[field_len] = '\0';
    }

    record->num_fields = field_index;
}

int main() {
    csv_record_t record;
    FILE *fp;

    fp = fopen("example.csv", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file\n");
        return 1;
    }

    while (1) {
        read_csv_record(&record, fp);
        if (record.num_fields == 0) {
            break;
        }
        printf("Record: %s\n", record.fields[0].field);
        printf("Fields: %s\n", record.fields[1].field);
        printf("Fields: %s\n", record.fields[2].field);
    }

    fclose(fp);
    return 0;
}