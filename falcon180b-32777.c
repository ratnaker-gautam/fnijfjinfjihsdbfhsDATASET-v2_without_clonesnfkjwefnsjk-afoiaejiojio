//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_TOKENS 100

typedef struct {
    char *name;
    char *value;
} metadata_t;

int parse_metadata(char *line, metadata_t *metadata) {
    char *equal_sign = strchr(line, '=');
    if (equal_sign == NULL) {
        return -1;
    }

    *equal_sign = '\0';
    metadata->name = strdup(line);
    metadata->value = strdup(equal_sign + 1);

    return 0;
}

void free_metadata(metadata_t *metadata) {
    free(metadata->name);
    free(metadata->value);
}

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    metadata_t metadata;
    int num_metadata = 0;

    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        if (parse_metadata(line, &metadata) == 0) {
            num_metadata++;

            if (num_metadata > MAX_TOKENS) {
                printf("Error: Too many metadata tokens\n");
                exit(1);
            }
        }
    }

    fclose(file);

    printf("File: %s\n", argv[1]);
    printf("Metadata:\n");

    for (int i = 0; i < num_metadata; i++) {
        printf("Name: %s\nValue: %s\n", metadata.name, metadata.value);
        free_metadata(&metadata);
    }

    return 0;
}