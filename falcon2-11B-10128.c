//Falcon2-11B DATASET v1.0 Category: Metadata Extractor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct metadata_struct {
    char name[MAX_SIZE];
    char description[MAX_SIZE];
    char author[MAX_SIZE];
} Metadata;

Metadata read_metadata(FILE* file) {
    Metadata metadata;
    char line[MAX_SIZE];
    char key[MAX_SIZE];
    char value[MAX_SIZE];

    while (fgets(line, sizeof(line), file)!= NULL) {
        if (strncmp(line, "name:", 5) == 0) {
            fgets(key, sizeof(key), file);
            fgets(value, sizeof(value), file);
            strncpy(metadata.name, value, sizeof(metadata.name) - 1);
        } else if (strncmp(line, "description:", 12) == 0) {
            fgets(key, sizeof(key), file);
            fgets(value, sizeof(value), file);
            strncpy(metadata.description, value, sizeof(metadata.description) - 1);
        } else if (strncmp(line, "author:", 6) == 0) {
            fgets(key, sizeof(key), file);
            fgets(value, sizeof(value), file);
            strncpy(metadata.author, value, sizeof(metadata.author) - 1);
        }
    }

    return metadata;
}

int main() {
    FILE* file = fopen("metadata.txt", "r");
    if (file == NULL) {
        printf("Error opening file!\n");
        return 1;
    }

    Metadata metadata = read_metadata(file);
    printf("Name: %s\n", metadata.name);
    printf("Description: %s\n", metadata.description);
    printf("Author: %s\n", metadata.author);

    fclose(file);
    return 0;
}