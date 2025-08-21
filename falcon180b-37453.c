//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_LENGTH 64
#define MAX_VALUE_LENGTH 256

// Data structure to hold key-value pairs
typedef struct {
    char key[MAX_KEY_LENGTH];
    char value[MAX_VALUE_LENGTH];
} KeyValuePair;

// Function to split a line into key-value pairs
void splitLine(char* line, KeyValuePair* pairs, int* numPairs) {
    char* token = strtok(line, "=");
    int i = 0;
    while (token!= NULL) {
        if (i >= *numPairs) {
            printf("Warning: Too many key-value pairs in line.\n");
            break;
        }
        strcpy(pairs[i].key, token);
        token = strtok(NULL, "=");
        if (token == NULL) {
            printf("Warning: Missing value for key '%s'.\n", pairs[i].key);
            break;
        }
        strcpy(pairs[i].value, token);
        i++;
        token = strtok(NULL, "=");
    }
    *numPairs = i;
}

// Function to print the metadata in a human-readable format
void printMetadata(KeyValuePair* pairs, int numPairs) {
    for (int i = 0; i < numPairs; i++) {
        printf("%s: %s\n", pairs[i].key, pairs[i].value);
    }
}

// Main function
int main(int argc, char* argv[]) {
    if (argc < 2) {
        printf("Usage: %s <metadata file>\n", argv[0]);
        return 1;
    }

    FILE* file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open metadata file.\n");
        return 1;
    }

    int numPairs = 0;
    KeyValuePair pairs[MAX_LINE_LENGTH / (MAX_KEY_LENGTH + MAX_VALUE_LENGTH)];

    char line[MAX_LINE_LENGTH];
    while (fgets(line, MAX_LINE_LENGTH, file)!= NULL) {
        splitLine(line, pairs, &numPairs);
        if (numPairs > 0) {
            printMetadata(pairs, numPairs);
        }
    }

    fclose(file);
    return 0;
}