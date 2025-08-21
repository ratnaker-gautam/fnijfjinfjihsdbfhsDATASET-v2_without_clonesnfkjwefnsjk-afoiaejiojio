//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 50
#define MAX_VALUE_LENGTH 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

int main(int argc, char *argv[]) {
    FILE *metadata_file;
    char line[MAX_LINE_LENGTH];
    char *key, *value;
    Metadata metadata;
    int line_number = 0;

    if (argc < 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        return 1;
    }

    metadata_file = fopen(argv[1], "r");
    if (metadata_file == NULL) {
        printf("Error: Could not open %s\n", argv[1]);
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, metadata_file)!= NULL) {
        line_number++;
        if (line[0] == '#') {
            continue;
        }

        key = line;
        value = strchr(line, ':');
        if (value == NULL) {
            printf("Error: Invalid metadata on line %d\n", line_number);
            continue;
        }
        *value++ = '\0';

        strncpy(metadata.key, key, MAX_KEY_LENGTH - 1);
        strncpy(metadata.value, value, MAX_VALUE_LENGTH - 1);
        metadata.key[MAX_KEY_LENGTH - 1] = '\0';
        metadata.value[MAX_VALUE_LENGTH - 1] = '\0';

        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    }

    fclose(metadata_file);
    return 0;
}