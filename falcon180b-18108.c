//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *input_file = NULL;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata = { 0 };
    char *key = NULL;
    char *value = NULL;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        char *line_copy = strdup(line);
        key = strtok(line_copy, ":");
        value = strtok(NULL, ":");

        if (key!= NULL && value!= NULL) {
            strncpy(metadata.key, key, MAX_KEY_LENGTH);
            strncpy(metadata.value, value, MAX_VALUE_LENGTH);

            printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
        }

        free(line_copy);
    }

    fclose(input_file);

    return 0;
}