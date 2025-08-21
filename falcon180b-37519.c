//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 256
#define MAX_VALUE_LENGTH 1024
#define MAX_NUM_KEY_VAL_PAIRS 100

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

int numKeyValuePairs = 0;
KeyValuePair keyValuePairs[MAX_NUM_KEY_VAL_PAIRS];

void addKeyValuePair(char* key, char* value) {
    if (numKeyValuePairs >= MAX_NUM_KEY_VAL_PAIRS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        exit(1);
    }
    strncpy(keyValuePairs[numKeyValuePairs].key, key, MAX_KEY_LENGTH);
    strncpy(keyValuePairs[numKeyValuePairs].value, value, MAX_VALUE_LENGTH);
    numKeyValuePairs++;
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <metadata_file>\n", argv[0]);
        return 1;
    }

    FILE* metadataFile = fopen(argv[1], "r");
    if (metadataFile == NULL) {
        printf("Error: Could not open metadata file.\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, metadataFile)!= NULL) {
        char* key = strtok(line, ":");
        char* value = strtok(NULL, ":");
        if (key == NULL || value == NULL) {
            printf("Error: Invalid metadata format.\n");
            fclose(metadataFile);
            return 1;
        }
        addKeyValuePair(key, value);
    }

    fclose(metadataFile);

    // Example usage of key-value pairs
    for (int i = 0; i < numKeyValuePairs; i++) {
        printf("Key: %s\nValue: %s\n", keyValuePairs[i].key, keyValuePairs[i].value);
    }

    return 0;
}