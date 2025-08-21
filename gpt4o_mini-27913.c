//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 100
#define MAX_UNIQUE_VALUES 100

// Structure to hold unique values and their counts
typedef struct {
    char value[MAX_LINE_LENGTH];
    int count;
} UniqueValue;

// Function prototypes
void readDataFromFile(const char *filename, char data[][MAX_LINE_LENGTH], int *dataSize);
void processUniqueValues(char data[][MAX_LINE_LENGTH], int dataSize, UniqueValue uniqueValues[], int *uniqueCount);
void displayResults(const UniqueValue uniqueValues[], int uniqueCount);

int main() {
    char data[MAX_UNIQUE_VALUES][MAX_LINE_LENGTH];
    UniqueValue uniqueValues[MAX_UNIQUE_VALUES];
    int dataSize = 0, uniqueCount = 0;

    // Read data from the file
    readDataFromFile("data.txt", data, &dataSize);
    
    // Process unique values
    processUniqueValues(data, dataSize, uniqueValues, &uniqueCount);
    
    // Display results
    displayResults(uniqueValues, uniqueCount);
    
    return 0;
}

// Function to read data from a file
void readDataFromFile(const char *filename, char data[][MAX_LINE_LENGTH], int *dataSize) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    while (fgets(data[*dataSize], MAX_LINE_LENGTH, file) != NULL) {
        // Remove newline character
        strtok(data[*dataSize], "\n");
        (*dataSize)++;
    }

    fclose(file);
}

// Function to process unique values and their counts
void processUniqueValues(char data[][MAX_LINE_LENGTH], int dataSize, UniqueValue uniqueValues[], int *uniqueCount) {
    for (int i = 0; i < dataSize; i++) {
        int found = 0;
        for (int j = 0; j < *uniqueCount; j++) {
            if (strcmp(data[i], uniqueValues[j].value) == 0) {
                uniqueValues[j].count++;
                found = 1;
                break;
            }
        }
        if (!found && *uniqueCount < MAX_UNIQUE_VALUES) {
            strcpy(uniqueValues[*uniqueCount].value, data[i]);
            uniqueValues[*uniqueCount].count = 1;
            (*uniqueCount)++;
        }
    }
}

// Function to display the results
void displayResults(const UniqueValue uniqueValues[], int uniqueCount) {
    printf("Unique Values and their Frequencies:\n");
    for (int i = 0; i < uniqueCount; i++) {
        printf("Value: %-20s Count: %d\n", uniqueValues[i].value, uniqueValues[i].count);
    }
}