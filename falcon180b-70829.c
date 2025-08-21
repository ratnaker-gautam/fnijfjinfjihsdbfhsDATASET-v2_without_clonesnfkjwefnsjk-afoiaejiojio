//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 32

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_LINE_LENGTH];
} metadata_t;

int main(int argc, char *argv[]) {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    metadata_t metadata;
    int key_length;
    int found_metadata = 0;

    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        key_length = 0;
        strcpy(metadata.key, "");
        strcpy(metadata.value, "");

        // Find the key
        char *key_start = strchr(line, ':');
        if (key_start == NULL) {
            continue;
        }
        key_start++;
        while (isspace(*key_start)) {
            key_start++;
        }
        while (!isspace(*key_start)) {
            if (key_length >= MAX_KEY_LENGTH - 1) {
                break;
            }
            metadata.key[key_length++] = tolower(*key_start);
            key_start++;
        }
        metadata.key[key_length] = '\0';

        // Find the value
        char *value_start = strchr(key_start, ':');
        if (value_start == NULL) {
            continue;
        }
        value_start++;
        while (isspace(*value_start)) {
            value_start++;
        }
        strncpy(metadata.value, value_start, MAX_LINE_LENGTH - 1);
        metadata.value[MAX_LINE_LENGTH - 1] = '\0';

        // Print the metadata
        printf("Key: %s\n", metadata.key);
        printf("Value: %s\n\n", metadata.value);
        found_metadata = 1;
    }

    if (!found_metadata) {
        printf("No metadata found.\n");
    }

    fclose(file);
    return 0;
}