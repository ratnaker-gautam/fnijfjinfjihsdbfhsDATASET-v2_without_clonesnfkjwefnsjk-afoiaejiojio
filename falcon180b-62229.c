//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

typedef struct {
    char *name;
    int index;
} field_t;

void add_field(field_t *fields, int count, char *name) {
    if (count >= MAX_FIELDS) {
        printf("Error: Maximum number of fields reached.\n");
        exit(1);
    }
    fields[count].name = strdup(name);
    fields[count].index = count;
    count++;
}

int compare_fields(const void *a, const void *b) {
    field_t *field1 = (field_t *)a;
    field_t *field2 = (field_t *)b;
    return strcmp(field1->name, field2->name);
}

int main(int argc, char **argv) {
    if (argc < 2) {
        printf("Usage: %s <csv_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file '%s'.\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    field_t fields[MAX_FIELDS];
    int field_count = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ",");
        while (token!= NULL) {
            add_field(fields, field_count, token);
            token = strtok(NULL, ",");
        }
        field_count++;
    }

    qsort(fields, field_count, sizeof(field_t), compare_fields);

    for (int i = 0; i < field_count; i++) {
        printf("%s\n", fields[i].name);
    }

    fclose(fp);
    return 0;
}