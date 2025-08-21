//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_FIELDS 50

struct field {
    char name[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
};

struct metadata {
    int num_fields;
    struct field fields[MAX_NUM_FIELDS];
};

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *token;
    struct metadata metadata = {0};

    if ((file = fopen("metadata.txt", "r")) == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        strcpy(metadata.fields[metadata.num_fields].name, token);
        token = strtok(NULL, ":");
        if (token == NULL) {
            continue;
        }

        strcpy(metadata.fields[metadata.num_fields].value, token);
        metadata.num_fields++;
    }

    fclose(file);

    printf("Number of fields: %d\n", metadata.num_fields);

    for (int i = 0; i < metadata.num_fields; i++) {
        printf("Field name: %s\n", metadata.fields[i].name);
        printf("Field value: %s\n", metadata.fields[i].value);
        printf("\n");
    }

    return 0;
}