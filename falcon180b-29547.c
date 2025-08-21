//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: light-weight
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 5
#define FIELD_SEPARATOR ","


typedef struct {
    char *name;
    char *value;
} field_t;

typedef struct {
    int num_fields;
    field_t fields[MAX_FIELDS];
} record_t;

void init_record(record_t *record) {
    record->num_fields = 0;
}

void add_field(record_t *record, char *name, char *value) {
    if (record->num_fields >= MAX_FIELDS) {
        printf("Error: Too many fields in record\n");
        return;
    }

    record->fields[record->num_fields].name = strdup(name);
    record->fields[record->num_fields].value = strdup(value);
    record->num_fields++;
}

void free_record(record_t *record) {
    for (int i = 0; i < record->num_fields; i++) {
        free(record->fields[i].name);
        free(record->fields[i].value);
    }
}

void print_record(record_t *record) {
    for (int i = 0; i < record->num_fields; i++) {
        printf("%s: %s\n", record->fields[i].name, record->fields[i].value);
    }
}

int main() {
    FILE *file = fopen("example.csv", "r");

    if (file == NULL) {
        printf("Error: Could not open file\n");
        return 1;
    }

    record_t record;
    init_record(&record);

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        char *token = strtok(line, FIELD_SEPARATOR);
        while (token!= NULL) {
            char *name = strtok(token, ":");
            char *value = strtok(NULL, ":");

            if (name == NULL || value == NULL) {
                printf("Error: Invalid record format\n");
                free_record(&record);
                fclose(file);
                return 1;
            }

            add_field(&record, name, value);

            token = strtok(NULL, FIELD_SEPARATOR);
        }
    }

    print_record(&record);

    free_record(&record);
    fclose(file);

    return 0;
}