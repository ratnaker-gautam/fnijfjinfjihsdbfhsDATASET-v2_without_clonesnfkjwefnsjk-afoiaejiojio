//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000

typedef struct {
    char *key;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    metadata_t metadata[MAX_KEY_LENGTH];
    int num_metadata = 0;

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *key = strtok(line, ":");
        if (key == NULL) {
            continue;
        }

        char *value = strtok(NULL, ":");
        if (value == NULL) {
            continue;
        }

        if (num_metadata == MAX_KEY_LENGTH) {
            printf("Error: Maximum number of metadata reached\n");
            return 1;
        }

        metadata[num_metadata].key = strdup(key);
        metadata[num_metadata].value = strdup(value);
        num_metadata++;
    }

    fclose(fp);

    printf("Metadata:\n");
    for (int i = 0; i < num_metadata; i++) {
        printf("%s: %s\n", metadata[i].key, metadata[i].value);
    }

    for (int i = 0; i < num_metadata; i++) {
        free(metadata[i].key);
        free(metadata[i].value);
    }

    return 0;
}