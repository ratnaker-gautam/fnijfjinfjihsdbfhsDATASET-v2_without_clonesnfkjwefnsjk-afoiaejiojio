//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_METADATA_KEY_LENGTH 32
#define MAX_METADATA_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_METADATA_KEY_LENGTH];
    char value[MAX_METADATA_VALUE_LENGTH];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    Metadata metadata[100]; // Assume maximum of 100 metadata entries
    int num_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *key = strtok(line, ":");
        char *value = strtok(NULL, ":");
        if (key == NULL || value == NULL) {
            printf("Error: Invalid metadata format in line %s\n", line);
            continue;
        }

        strncpy(metadata[num_metadata].key, key, MAX_METADATA_KEY_LENGTH - 1);
        strncpy(metadata[num_metadata].value, value, MAX_METADATA_VALUE_LENGTH - 1);
        num_metadata++;
    }

    fclose(fp);

    printf("Number of metadata entries: %d\n", num_metadata);
    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}