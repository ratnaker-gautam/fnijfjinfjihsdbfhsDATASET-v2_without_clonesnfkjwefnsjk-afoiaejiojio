//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    int value;
} metadata_t;

metadata_t *parse_metadata(char *line) {
    metadata_t *metadata = (metadata_t *)malloc(sizeof(metadata_t));
    char *token = strtok(line, ":");
    while (token!= NULL) {
        if (strcmp(token, "name") == 0) {
            metadata->name = strdup(strtok(NULL, ":"));
        } else if (strcmp(token, "value") == 0) {
            metadata->value = atoi(strtok(NULL, ":"));
        }
        token = strtok(NULL, ":");
    }
    return metadata;
}

void print_metadata(metadata_t *metadata) {
    if (metadata!= NULL) {
        printf("Name: %s\nValue: %d\n", metadata->name, metadata->value);
    }
}

void free_metadata(metadata_t *metadata) {
    if (metadata!= NULL) {
        free(metadata->name);
        free(metadata);
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_SIZE];
    metadata_t *metadata = NULL;

    file = fopen("metadata.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        metadata = parse_metadata(line);
        if (metadata!= NULL) {
            print_metadata(metadata);
        }
    }

    fclose(file);
    free_metadata(metadata);
    return 0;
}