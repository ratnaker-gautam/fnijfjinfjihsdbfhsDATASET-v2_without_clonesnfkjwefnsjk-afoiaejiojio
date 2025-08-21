//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Sherlock Holmes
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
    FILE *file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;
    int in_metadata = 0;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        if (strncmp(line, "---", 3) == 0) {
            in_metadata =!in_metadata;
        } else if (in_metadata) {
            if (sscanf(line, "%31s: %255s", metadata.key, metadata.value)!= 2) {
                fprintf(stderr, "Invalid metadata format: %s\n", line);
                return 1;
            }
        }
    }

    fclose(file);

    if (in_metadata) {
        fprintf(stderr, "Unexpected end of file in metadata section\n");
        return 1;
    }

    return 0;
}