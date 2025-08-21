//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1000
#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 200

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *fp;
    char line[MAX_LINE_LENGTH];
    char *key, *value;
    Metadata metadata;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error opening file %s\n", argv[1]);
        return 1;
    }

    metadata.key[0] = '\0';
    metadata.value[0] = '\0';

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        // Remove leading/trailing spaces
        line[strcspn(line, "\r\n")] = '\0';
        line[strspn(line, " \t")] = '\0';

        // Skip empty lines
        if (line[0] == '\0') {
            continue;
        }

        // Check for key-value pair
        key = strtok(line, ":");
        value = strtok(NULL, ":");

        // Update metadata
        if (key!= NULL && value!= NULL) {
            strncpy(metadata.key, key, MAX_KEY_LENGTH - 1);
            strncpy(metadata.value, value, MAX_VALUE_LENGTH - 1);
        }
    }

    fclose(fp);

    // Print metadata
    printf("Key: %s\n", metadata.key);
    printf("Value: %s\n", metadata.value);

    return 0;
}