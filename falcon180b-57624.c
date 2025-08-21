//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024

typedef struct {
    char *key;
    char *value;
} Metadata;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Metadata metadata;
    char *key, *value;
    int found_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: could not open file '%s'.\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        key = strstr(line, "Metadata");
        if (key!= NULL) {
            value = strchr(key, ':') + 1;
            metadata.key = strdup(key);
            metadata.value = strdup(value);
            found_metadata = 1;
        }
    }

    if (found_metadata) {
        printf("Metadata found:\n");
        printf("Key: %s\n", metadata.key);
        printf("Value: %s\n", metadata.value);
    } else {
        printf("No metadata found.\n");
    }

    fclose(file);
    free(metadata.key);
    free(metadata.value);

    return 0;
}