//Falcon2-11B DATASET v1.0 Category: Building a CSV Reader ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100
#define MAX_FIELD_LENGTH 100

typedef struct {
    char *name;
    char *value;
} Field;

typedef struct {
    Field fields[MAX_FIELDS];
    int num_fields;
} Data;

int parse_csv(FILE *fp, Data *data) {
    char line[MAX_LINE_LENGTH];
    char *field;
    int field_index = 0;

    while (fgets(line, sizeof(line), fp)!= NULL) {
        char *name = strtok(line, ",");
        while (name!= NULL) {
            Field *field_data = &data->fields[field_index];
            field_data->name = strdup(name);
            field_data->value = NULL;

            name = strtok(NULL, ",");
            field_index++;
        }
    }

    return field_index;
}

int main(int argc, char *argv[]) {
    FILE *fp;
    Data data;

    if (argc < 2) {
        fprintf(stderr, "Usage: %s filename\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    data.num_fields = parse_csv(fp, &data);

    if (data.num_fields <= 0) {
        fprintf(stderr, "Error parsing CSV file\n");
        return 1;
    }

    printf("CSV Data:\n");
    for (int i = 0; i < data.num_fields; i++) {
        Field *field_data = &data.fields[i];
        printf("%s: %s\n", field_data->name, field_data->value!= NULL? field_data->value : "");
    }

    fclose(fp);
    return 0;
}