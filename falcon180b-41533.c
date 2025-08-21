//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 256

typedef struct {
    char *name;
    char *value;
} Metadata;

void add_metadata(Metadata *metadata, char *name, char *value) {
    metadata->name = name;
    metadata->value = value;
}

void print_metadata(Metadata metadata) {
    printf("Name: %s\nValue: %s\n", metadata.name, metadata.value);
}

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    Metadata metadata = {NULL, NULL};
    char line[MAX_LINE_SIZE];

    while (fgets(line, MAX_LINE_SIZE, file)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            char *name = strtok(line + 6, ":");
            char *value = strtok(NULL, ":");

            if (name!= NULL && value!= NULL) {
                add_metadata(&metadata, name, value);
            }
        }
    }

    fclose(file);

    if (metadata.name!= NULL) {
        print_metadata(metadata);
    } else {
        printf("No metadata found.\n");
    }

    return 0;
}