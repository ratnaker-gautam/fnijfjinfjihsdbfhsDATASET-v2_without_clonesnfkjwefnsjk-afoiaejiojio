//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELD_LENGTH 1024
#define MAX_NUM_FIELDS 10

typedef struct {
    char *name;
    char *value;
} field_t;

typedef struct {
    field_t fields[MAX_NUM_FIELDS];
    int num_fields;
} record_t;

typedef struct {
    record_t records[MAX_NUM_FIELDS];
    int num_records;
} resume_t;

void add_field(field_t *fields, int *num_fields, char *name, char *value) {
    if (*num_fields >= MAX_NUM_FIELDS) {
        printf("Error: Too many fields\n");
        return;
    }

    fields[*num_fields].name = strdup(name);
    fields[*num_fields].value = strdup(value);

    (*num_fields)++;
}

void add_record(record_t *records, int *num_records) {
    if (*num_records >= MAX_NUM_FIELDS) {
        printf("Error: Too many records\n");
        return;
    }

    records[*num_records].num_fields = 0;

    (*num_records)++;
}

void add_field_to_record(field_t *fields, int num_fields, record_t *record) {
    if (record->num_fields >= MAX_NUM_FIELDS) {
        printf("Error: Too many fields in record\n");
        return;
    }

    record->fields[record->num_fields] = fields[0];
    record->num_fields++;
}

int main() {
    char line[MAX_LINE_LENGTH];
    char *token;
    char *name;
    char *value;
    resume_t resume;

    resume.num_records = 0;

    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        if (strlen(line) == 0) {
            // End of record
            add_record(&resume.records, &resume.num_records);
        } else {
            token = strtok(line, ":");
            name = strtok(NULL, ":");
            value = strtok(NULL, ":");

            if (name == NULL || value == NULL) {
                printf("Error: Invalid line format\n");
                return 1;
            }

            add_field(&resume.records[resume.num_records - 1].fields, &resume.records[resume.num_records - 1].num_fields, name, value);
        }
    }

    return 0;
}