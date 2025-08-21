//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 1024

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

int main(int argc, char **argv) {
    FILE *file = NULL;
    metadata_t metadata = {0};
    char line[MAX_LINE_LENGTH] = {0};
    char *key = NULL;
    char *value = NULL;
    char *delimiter = "=";
    int line_count = 0;

    // Open the input file
    if (argc < 2) {
        printf("Error: Please provide a filename as an argument.\n");
        return 1;
    }
    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s.\n", argv[1]);
        return 1;
    }

    // Read the file and extract metadata
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        line_count++;
        // Skip empty lines
        if (line[0] == '\n')
            continue;
        // Skip comments
        if (line[0] == '#')
            continue;
        // Extract key-value pair
        key = line;
        value = strchr(line, *delimiter);
        if (value == NULL) {
            printf("Error: Invalid metadata format on line %d.\n", line_count);
            continue;
        }
        *value = '\0';
        value++;
        // Trim leading/trailing whitespace
        while (isspace(*key))
            key++;
        while (isspace(*value))
            value++;
        // Copy key and value to metadata struct
        strncpy(metadata.key, key, MAX_KEY_LENGTH);
        strncpy(metadata.value, value, MAX_VALUE_LENGTH);
        // Print metadata
        printf("Key: %s\n", metadata.key);
        printf("Value: %s\n\n", metadata.value);
    }

    // Close the input file
    fclose(file);
    return 0;
}