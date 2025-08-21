//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

void parse_metadata(metadata_t *metadata, char *line) {
    char *key = strtok(line, ": ");
    char *value = strtok(NULL, ":");

    if (key && value) {
        metadata->name = strdup(key);
        metadata->value = strdup(value);
    }
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    metadata_t metadata;

    if (argc!= 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (!file) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    metadata.name = NULL;
    metadata.value = NULL;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        parse_metadata(&metadata, line);
        printf("Name: %s\nValue: %s\n\n", metadata.name, metadata.value);
    }

    fclose(file);
    free(metadata.name);
    free(metadata.value);

    return 0;
}