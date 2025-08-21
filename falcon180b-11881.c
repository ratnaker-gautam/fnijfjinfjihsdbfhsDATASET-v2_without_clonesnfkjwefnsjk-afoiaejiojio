//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 20

typedef struct {
    char *name;
    char *value;
} field_t;

typedef struct {
    field_t fields[MAX_NUM_FIELDS];
    int num_fields;
} record_t;

record_t *parse_record(char *line) {
    record_t *record = malloc(sizeof(record_t));
    if (record == NULL) {
        fprintf(stderr, "Error: Out of memory.\n");
        exit(1);
    }
    record->num_fields = 0;
    char *token = strtok(line, ",");
    while (token!= NULL && record->num_fields < MAX_NUM_FIELDS) {
        field_t *field = malloc(sizeof(field_t));
        if (field == NULL) {
            fprintf(stderr, "Error: Out of memory.\n");
            exit(1);
        }
        field->name = strdup(token);
        field->value = strdup("");
        record->fields[record->num_fields++] = *field;
        token = strtok(NULL, ",");
    }
    return record;
}

void print_record(record_t *record) {
    for (int i = 0; i < record->num_fields; i++) {
        printf("%s: %s\n", record->fields[i].name, record->fields[i].value);
    }
}

int main() {
    char line[MAX_LINE_LENGTH];
    record_t *record;
    while (fgets(line, MAX_LINE_LENGTH, stdin)!= NULL) {
        record = parse_record(line);
        print_record(record);
        for (int i = 0; i < record->num_fields; i++) {
            free(record->fields[i].name);
            free(record->fields[i].value);
        }
        free(record);
    }
    return 0;
}