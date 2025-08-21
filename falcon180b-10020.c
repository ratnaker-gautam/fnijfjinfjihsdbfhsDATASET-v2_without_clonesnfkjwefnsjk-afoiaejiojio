//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

void read_metadata(FILE *file, metadata_t *metadata) {
    char line[MAX_LINE_LENGTH];
    char *name = NULL;
    char *value = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (line[0] == '#') {
            continue;
        }

        char *ptr = strchr(line, ':');
        if (ptr == NULL) {
            continue;
        }

        *ptr = '\0';
        name = strdup(line);
        value = strdup(ptr + 1);

        metadata->name = name;
        metadata->value = value;
        break;
    }
}

void print_metadata(metadata_t *metadata) {
    printf("Name: %s\nValue: %s\n", metadata->name, metadata->value);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'\n", argv[1]);
        return 1;
    }

    metadata_t metadata;
    read_metadata(file, &metadata);
    print_metadata(&metadata);

    fclose(file);
    free(metadata.name);
    free(metadata.value);

    return 0;
}