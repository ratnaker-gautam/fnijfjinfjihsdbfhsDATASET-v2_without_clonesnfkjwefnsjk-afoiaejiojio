//Falcon-180B DATASET v1.0 Category: Resume Parsing System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VAL_LENGTH 1024

// Struct to hold key-value pairs
typedef struct {
    char key[MAX_KEY_LENGTH];
    char val[MAX_VAL_LENGTH];
} KeyValPair;

// Function to split a line into key-value pairs
void splitLine(char* line, KeyValPair* pairs, int numPairs) {
    int i = 0;
    char* key = strtok(line, ",");
    while (key!= NULL && i < numPairs) {
        strncpy(pairs[i].key, key, MAX_KEY_LENGTH);
        key = strtok(NULL, ",");
        if (key == NULL) break;
        strncpy(pairs[i].val, key, MAX_VAL_LENGTH);
        i++;
    }
}

// Function to write key-value pairs to a file
void writePairs(FILE* fp, KeyValPair* pairs, int numPairs) {
    for (int i = 0; i < numPairs; i++) {
        fprintf(fp, "%s,%s\n", pairs[i].key, pairs[i].val);
    }
}

// Function to read key-value pairs from a file
void readPairs(FILE* fp, KeyValPair* pairs, int numPairs) {
    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, fp)!= NULL) {
        splitLine(line, pairs, numPairs);
    }
}

int main() {
    // Initialize key-value pairs
    KeyValPair pairs[10];
    strcpy(pairs[0].key, "Name");
    strcpy(pairs[0].val, "John Doe");
    strcpy(pairs[1].key, "Age");
    strcpy(pairs[1].val, "30");
    strcpy(pairs[2].key, "Occupation");
    strcpy(pairs[2].val, "Programmer");

    // Write key-value pairs to file
    FILE* fp = fopen("example.csv", "w");
    writePairs(fp, pairs, 3);
    fclose(fp);

    // Read key-value pairs from file
    fp = fopen("example.csv", "r");
    readPairs(fp, pairs, 10);
    fclose(fp);

    // Print key-value pairs
    for (int i = 0; i < 3; i++) {
        printf("%s: %s\n", pairs[i].key, pairs[i].val);
    }

    return 0;
}