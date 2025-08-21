//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_VALUE_PAIRS 100

typedef struct {
    char* key;
    char* value;
} KeyValuePair;

void addKeyValuePair(KeyValuePair* pairs, int numPairs, char* key, char* value) {
    if (numPairs >= MAX_KEY_VALUE_PAIRS) {
        printf("Error: Too many key-value pairs!\n");
        exit(1);
    }
    pairs[numPairs].key = key;
    pairs[numPairs].value = value;
    numPairs++;
}

int main(int argc, char** argv) {
    if (argc < 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    FILE* fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open metadata file!\n");
        return 1;
    }

    char line[MAX_LINE_LENGTH];
    int numPairs = 0;
    KeyValuePair pairs[MAX_KEY_VALUE_PAIRS];

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char* equalSign = strchr(line, '=');
        if (equalSign == NULL) {
            printf("Error: Invalid metadata format!\n");
            fclose(fp);
            return 1;
        }
        *equalSign = '\0';
        char* key = line;
        char* value = equalSign + 1;
        addKeyValuePair(pairs, numPairs, key, value);
    }

    fclose(fp);

    for (int i = 0; i < numPairs; i++) {
        printf("%s: %s\n", pairs[i].key, pairs[i].value);
    }

    return 0;
}