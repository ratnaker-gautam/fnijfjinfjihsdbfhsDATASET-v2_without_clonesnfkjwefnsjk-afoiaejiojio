//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_SIZE 1024
#define MAX_KEY_SIZE 32

typedef struct {
    char key[MAX_KEY_SIZE];
    char value[MAX_LINE_SIZE];
} metadata_t;

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        exit(1);
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        exit(1);
    }

    metadata_t metadata[MAX_LINE_SIZE];
    int num_metadata = 0;

    char line[MAX_LINE_SIZE];
    while (fgets(line, MAX_LINE_SIZE, fp)!= NULL) {
        char *key = strtok(line, "=");
        char *value = strtok(NULL, "\n");

        if (key == NULL || value == NULL) {
            continue;
        }

        strncpy(metadata[num_metadata].key, key, MAX_KEY_SIZE);
        strncpy(metadata[num_metadata].value, value, MAX_LINE_SIZE);
        num_metadata++;
    }

    fclose(fp);

    printf("Filename: %s\n", argv[1]);
    printf("Number of metadata: %d\n", num_metadata);

    for (int i = 0; i < num_metadata; i++) {
        printf("Key: %s\nValue: %s\n", metadata[i].key, metadata[i].value);
    }

    return 0;
}