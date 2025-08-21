//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 256
#define MAX_KEY_LENGTH 32
#define MAX_VALUE_LENGTH 256

typedef struct {
    char *key;
    char *value;
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *input_file;
    char line[MAX_LINE_LENGTH];
    char *key, *value;
    metadata_t metadata;
    int in_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, input_file)!= NULL) {
        if (in_metadata) {
            if (strlen(line) == 0 || line[0] == '}') {
                in_metadata = 0;
            } else {
                key = strtok(line, ": ");
                value = strtok(NULL, ": ");
                if (key == NULL || value == NULL) {
                    printf("Error: Invalid metadata.\n");
                    fclose(input_file);
                    return 1;
                }
                metadata.key = strdup(key);
                metadata.value = strdup(value);
                printf("{ \"%s\": \"%s\" }\n", metadata.key, metadata.value);
            }
        } else if (strncmp(line, "metadata {", 9) == 0) {
            in_metadata = 1;
        }
    }

    fclose(input_file);
    return 0;
}