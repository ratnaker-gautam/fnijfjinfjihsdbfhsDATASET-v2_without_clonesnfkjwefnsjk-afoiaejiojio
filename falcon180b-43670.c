//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *name;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file.\n");
        return 1;
    }

    metadata.name = NULL;
    metadata.value = NULL;

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strstr(line, "name=")!= NULL) {
            char *name_start = strstr(line, "name=") + strlen("name=");
            metadata.name = strdup(name_start);
        } else if (strstr(line, "value=")!= NULL) {
            char *value_start = strstr(line, "value=") + strlen("value=");
            metadata.value = strdup(value_start);
        }
    }

    fclose(file);

    if (metadata.name == NULL || metadata.value == NULL) {
        printf("Error: metadata not found in file.\n");
        return 1;
    }

    printf("Name: %s\n", metadata.name);
    printf("Value: %s\n", metadata.value);

    free(metadata.name);
    free(metadata.value);

    return 0;
}