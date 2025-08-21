//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_SIZE 1024

typedef struct {
    char *name;
    char *value;
} Metadata;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_SIZE];
    char *key, *value;
    Metadata metadata;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        exit(1);
    }

    metadata.name = NULL;
    metadata.value = NULL;

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        key = strtok(line, ": ");
        value = strtok(NULL, ": ");

        if (key == NULL || value == NULL) {
            continue;
        }

        if (metadata.name == NULL) {
            metadata.name = key;
            metadata.value = value;
        } else {
            printf("Found metadata: %s = %s\n", metadata.name, metadata.value);
            metadata.name = key;
            metadata.value = value;
        }
    }

    if (metadata.name!= NULL) {
        printf("Found metadata: %s = %s\n", metadata.name, metadata.value);
    }

    fclose(file);
    exit(0);
}