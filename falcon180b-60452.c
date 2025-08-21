//Falcon-180B DATASET v1.0 Category: Metadata Extractor ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINE_LENGTH 1024
#define MAX_KEY_VALUE_LENGTH 256
#define MAX_NUM_KEY_VALUES 100

// Struct to hold a key-value pair
typedef struct {
    char key[MAX_KEY_VALUE_LENGTH];
    char value[MAX_KEY_VALUE_LENGTH];
} KeyValuePair;

// Struct to hold metadata information
typedef struct {
    int numKeyValuePairs;
    KeyValuePair keyValuePairs[MAX_NUM_KEY_VALUES];
} Metadata;

// Function to read in a line of text and return a pointer to it
char* readLine(FILE* file) {
    char* line = (char*) malloc(MAX_LINE_LENGTH);
    fgets(line, MAX_LINE_LENGTH, file);
    return line;
}

// Function to extract key-value pairs from a line of text
void extractKeyValuePairs(char* line, Metadata* metadata) {
    char* key = strtok(line, ":");
    char* value = strtok(NULL, ":");

    if (key!= NULL && value!= NULL) {
        strcpy(metadata->keyValuePairs[metadata->numKeyValuePairs].key, key);
        strcpy(metadata->keyValuePairs[metadata->numKeyValuePairs].value, value);
        metadata->numKeyValuePairs++;
    }
}

// Function to write metadata information to a file
void writeMetadata(FILE* file, Metadata* metadata) {
    fprintf(file, "Number of key-value pairs: %d\n", metadata->numKeyValuePairs);
    for (int i = 0; i < metadata->numKeyValuePairs; i++) {
        fprintf(file, "Key: %s\nValue: %s\n", metadata->keyValuePairs[i].key, metadata->keyValuePairs[i].value);
    }
}

// Function to extract metadata from a text file
void extractMetadata(char* fileName, Metadata* metadata) {
    FILE* file = fopen(fileName, "r");

    if (file == NULL) {
        printf("Error: could not open file %s\n", fileName);
        exit(1);
    }

    char* line = readLine(file);

    while (line!= NULL) {
        extractKeyValuePairs(line, metadata);
        line = readLine(file);
    }

    fclose(file);
}

int main() {
    Metadata metadata;
    metadata.numKeyValuePairs = 0;

    char* fileName = "metadata.txt";
    extractMetadata(fileName, &metadata);

    char* outputFileName = "metadata_output.txt";
    FILE* outputFile = fopen(outputFileName, "w");

    if (outputFile == NULL) {
        printf("Error: could not create output file %s\n", outputFileName);
        exit(1);
    }

    writeMetadata(outputFile, &metadata);

    fclose(outputFile);
    return 0;
}