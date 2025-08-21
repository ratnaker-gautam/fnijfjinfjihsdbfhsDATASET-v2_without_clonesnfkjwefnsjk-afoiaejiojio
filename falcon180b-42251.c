//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_NUM_KEYS 100

typedef struct {
    char name[MAX_LINE_LENGTH];
    char value[MAX_LINE_LENGTH];
} KeyValue;

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <filename>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    int numKeys = 0;
    KeyValue keys[MAX_NUM_KEYS];
    char line[MAX_LINE_LENGTH];

    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        char *token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        char *key = strtok(NULL, ":");
        if (key == NULL) {
            continue;
        }

        if (numKeys >= MAX_NUM_KEYS) {
            printf("Error: Maximum number of keys reached\n");
            fclose(fp);
            return 1;
        }

        strcpy(keys[numKeys].name, token);
        strcpy(keys[numKeys].value, key);
        numKeys++;
    }

    fclose(fp);

    printf("Number of keys: %d\n", numKeys);

    for (int i = 0; i < numKeys; i++) {
        printf("%s: %s\n", keys[i].name, keys[i].value);
    }

    return 0;
}