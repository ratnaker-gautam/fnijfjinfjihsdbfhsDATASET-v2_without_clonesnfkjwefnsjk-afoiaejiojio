//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 100
#define MAX_FIELDS 10
#define MAX_FIELD_LENGTH 50

typedef struct {
    char fields[MAX_FIELDS][MAX_FIELD_LENGTH];
} Record;

typedef struct {
    Record records[MAX_RECORDS];
    int count;
} Dataset;

void initializeDataset(Dataset *dataset) {
    dataset->count = 0;
}

int loadData(const char *filename, Dataset *dataset) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return -1;
    }

    char line[256];
    while (fgets(line, sizeof(line), file)) {
        if (dataset->count >= MAX_RECORDS) {
            fprintf(stderr, "Maximum record limit reached.\n");
            return dataset->count;
        }

        char *token = strtok(line, ",");

        int fieldIndex = 0;
        while (token != NULL && fieldIndex < MAX_FIELDS) {
            strncpy(dataset->records[dataset->count].fields[fieldIndex], token, MAX_FIELD_LENGTH - 1);
            dataset->records[dataset->count].fields[fieldIndex][MAX_FIELD_LENGTH - 1] = '\0'; // Ensure null termination
            token = strtok(NULL, ",");
            fieldIndex++;
        }
        dataset->count++;
    }

    fclose(file);
    return dataset->count;
}

void displayRecords(const Dataset *dataset) {
    for (int i = 0; i < dataset->count; i++) {
        for (int j = 0; j < MAX_FIELDS; j++) {
            if (strlen(dataset->records[i].fields[j]) > 0) {
                printf("%s ", dataset->records[i].fields[j]);
            }
        }
        printf("\n");
    }
}

int countUniqueValues(const Dataset *dataset, int fieldIndex) {
    char uniqueValues[MAX_RECORDS][MAX_FIELD_LENGTH];
    int uniqueCount = 0;

    for (int i = 0; i < dataset->count; i++) {
        int isUnique = 1;
        for (int j = 0; j < uniqueCount; j++) {
            if (strcmp(dataset->records[i].fields[fieldIndex], uniqueValues[j]) == 0) {
                isUnique = 0;
                break;
            }
        }
        if (isUnique) {
            strcpy(uniqueValues[uniqueCount], dataset->records[i].fields[fieldIndex]);
            uniqueCount++;
        }
    }

    return uniqueCount;
}

int main() {
    Dataset dataset;
    initializeDataset(&dataset);

    const char *filename = "data.csv"; // Use your own CSV file
    int recordsLoaded = loadData(filename, &dataset);
    printf("Records loaded: %d\n", recordsLoaded);

    displayRecords(&dataset);

    int fieldToAnalyze = 0; // Change this to analyze a different field
    int uniqueValueCount = countUniqueValues(&dataset, fieldToAnalyze);
    printf("Unique values in field %d: %d\n", fieldToAnalyze, uniqueValueCount);

    return 0;
}