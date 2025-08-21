//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: careful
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
    if (argc < 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    FILE *metadataFile = fopen(argv[1], "r");
    if (metadataFile == NULL) {
        printf("Error opening metadata file: %s\n", argv[1]);
        return 1;
    }

    KeyValuePair keyValuePairs[MAX_KEY_VALUE_PAIRS];
    int numKeyValuePairs = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, metadataFile)!= NULL) {
        char *key = strtok(line, "=");
        char *value = strtok(NULL, "\n");

        if (key == NULL || value == NULL) {
            printf("Invalid metadata format: %s\n", line);
            continue;
        }

        if (numKeyValuePairs >= MAX_KEY_VALUE_PAIRS) {
            printf("Reached maximum number of key-value pairs\n");
            break;
        }

        KeyValuePair *pair = &keyValuePairs[numKeyValuePairs];
        pair->key = strdup(key);
        pair->value = strdup(value);
        numKeyValuePairs++;
    }

    fclose(metadataFile);

    printf("Key-value pairs:\n");
    for (int i = 0; i < numKeyValuePairs; i++) {
        printf("%s=%s\n", keyValuePairs[i].key, keyValuePairs[i].value);
    }

    return 0;
}