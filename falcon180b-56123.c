//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_VALUE_PAIRS 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 128

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

typedef struct {
    int numPairs;
    KeyValuePair pairs[MAX_KEY_VALUE_PAIRS];
} Metadata;

void readLine(char* line, FILE* file) {
    fgets(line, MAX_LINE_LENGTH, file);
    line[strcspn(line, "\n")] = '\0';
}

void addPair(Metadata* metadata) {
    if (metadata->numPairs >= MAX_KEY_VALUE_PAIRS) {
        printf("Error: Maximum number of key-value pairs reached.\n");
        return;
    }

    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
    readLine(key, stdin);
    readLine(value, stdin);

    strncpy(metadata->pairs[metadata->numPairs].key, key, MAX_KEY_LENGTH);
    strncpy(metadata->pairs[metadata->numPairs].value, value, MAX_VALUE_LENGTH);
    metadata->numPairs++;
}

void printMetadata(Metadata* metadata) {
    for (int i = 0; i < metadata->numPairs; i++) {
        printf("%s: %s\n", metadata->pairs[i].key, metadata->pairs[i].value);
    }
}

int main() {
    Metadata metadata = {0};

    printf("Enter key-value pairs (type 'done' when finished):\n");
    while (1) {
        char line[MAX_LINE_LENGTH];
        readLine(line, stdin);

        if (strcmp(line, "done") == 0) {
            break;
        }

        addPair(&metadata);
    }

    printf("Metadata:\n");
    printMetadata(&metadata);

    return 0;
}