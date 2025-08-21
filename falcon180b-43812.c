//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024 // Maximum length of a line
#define MAX_KEY_LENGTH 32 // Maximum length of a key
#define MAX_VALUE_LENGTH 1024 // Maximum length of a value

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} Metadata;

int main(int argc, char* argv[]) {
    FILE* inputFile;
    char line[MAX_LINE_LENGTH];
    Metadata metadata;

    if (argc!= 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fgets(line, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char* key;
        char* value;
        int keyLength;
        int valueLength;

        // Remove newline character from the end of the line
        line[strcspn(line, "\n")] = '\0';

        // Find the key-value pair
        key = strtok(line, ":");
        if (key == NULL) {
            continue;
        }
        value = strtok(NULL, ":");
        if (value == NULL) {
            continue;
        }

        // Check if key and value are within maximum lengths
        keyLength = strlen(key);
        valueLength = strlen(value);
        if (keyLength > MAX_KEY_LENGTH || valueLength > MAX_VALUE_LENGTH) {
            continue;
        }

        // Copy key and value to metadata struct
        strcpy(metadata.key, key);
        strcpy(metadata.value, value);

        // Print metadata
        printf("Key: %s\nValue: %s\n", metadata.key, metadata.value);
    }

    fclose(inputFile);
    return 0;
}