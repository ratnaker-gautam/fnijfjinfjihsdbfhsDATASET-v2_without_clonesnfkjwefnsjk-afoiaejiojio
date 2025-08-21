//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} Metadata;

int parse_metadata(char *line, Metadata *metadata) {
    char *name = strtok(line, ":");
    char *value = strtok(NULL, ":");

    if (name == NULL || value == NULL) {
        return 0;
    }

    metadata->name = strdup(name);
    metadata->value = strdup(value);

    return 1;
}

void print_metadata(Metadata *metadata) {
    printf("Name: %s\nValue: %s\n", metadata->name, metadata->value);
}

int main() {
    FILE *file = fopen("example.txt", "r");

    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Metadata metadata;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (parse_metadata(line, &metadata)) {
            print_metadata(&metadata);
        }
    }

    fclose(file);

    return 0;
}