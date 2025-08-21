//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_VALUE_PAIRS 100

typedef struct {
    char *key;
    char *value;
} KeyValuePair;

int main(int argc, char *argv[]) {
    FILE *inputFile = NULL;
    char inputLine[MAX_LINE_LENGTH];
    int numKeyValuePairs = 0;
    KeyValuePair keyValuePairs[MAX_KEY_VALUE_PAIRS];

    if (argc < 2) {
        printf("Usage: %s <input_file>\n", argv[0]);
        return 1;
    }

    inputFile = fopen(argv[1], "r");
    if (inputFile == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    while (fgets(inputLine, MAX_LINE_LENGTH, inputFile)!= NULL) {
        char *key = strtok(inputLine, ":");
        char *value = strtok(NULL, ":");

        if (key == NULL || value == NULL) {
            continue;
        }

        keyValuePairs[numKeyValuePairs].key = strdup(key);
        keyValuePairs[numKeyValuePairs].value = strdup(value);
        numKeyValuePairs++;

        if (numKeyValuePairs == MAX_KEY_VALUE_PAIRS) {
            break;
        }
    }

    fclose(inputFile);

    printf("Metadata:\n");
    for (int i = 0; i < numKeyValuePairs; i++) {
        printf("%s: %s\n", keyValuePairs[i].key, keyValuePairs[i].value);
    }

    for (int i = 0; i < numKeyValuePairs; i++) {
        free(keyValuePairs[i].key);
        free(keyValuePairs[i].value);
    }

    return 0;
}