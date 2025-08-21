//Falcon-180B DATASET v1.0 Category: Database Indexing System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_KEY_LENGTH 100
#define MAX_VALUE_LENGTH 1000
#define MAX_NUM_KEYS 100
#define MAX_NUM_VALUES 1000

typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

void readFromFile(char *filename, KeyValuePair *pairs, int *numPairs) {
    FILE *fp;
    char line[MAX_VALUE_LENGTH];
    int i = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    while (fgets(line, MAX_VALUE_LENGTH, fp)!= NULL) {
        if (i >= MAX_NUM_KEYS || i >= MAX_NUM_VALUES) {
            printf("Error: Reached maximum number of keys or values\n");
            exit(1);
        }
        strcpy(pairs[i].key, line);
        i++;
    }

    *numPairs = i;
    fclose(fp);
}

void writeToFile(char *filename, KeyValuePair *pairs, int numPairs) {
    FILE *fp;
    int i;

    fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }

    for (i = 0; i < numPairs; i++) {
        fprintf(fp, "%s\n", pairs[i].value);
    }

    fclose(fp);
}

void sortPairs(KeyValuePair *pairs, int numPairs) {
    int i, j;
    char tempKey[MAX_KEY_LENGTH];
    char tempValue[MAX_VALUE_LENGTH];

    for (i = 0; i < numPairs - 1; i++) {
        for (j = i + 1; j < numPairs; j++) {
            if (strcmp(pairs[i].key, pairs[j].key) > 0) {
                strcpy(tempKey, pairs[i].key);
                strcpy(pairs[i].key, pairs[j].key);
                strcpy(pairs[j].key, tempKey);

                strcpy(tempValue, pairs[i].value);
                strcpy(pairs[i].value, pairs[j].value);
                strcpy(pairs[j].value, tempValue);
            }
        }
    }
}

int main() {
    KeyValuePair pairs[MAX_NUM_KEYS];
    int numPairs;

    readFromFile("data.txt", pairs, &numPairs);
    sortPairs(pairs, numPairs);
    writeToFile("sorted_data.txt", pairs, numPairs);

    return 0;
}