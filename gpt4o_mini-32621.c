//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum size for the datasets
#define MAX_DATAPOINTS 1000
#define MAX_FEATURES 10
#define FILENAME "data.txt"

// Function to read the dataset from a file
int readDataset(char dataset[MAX_DATAPOINTS][MAX_FEATURES], int *rows) {
    FILE *file = fopen(FILENAME, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    *rows = 0;
    while (fgets(dataset[*rows], sizeof(dataset[*rows]), file) && *rows < MAX_DATAPOINTS) {
        dataset[*rows][strcspn(dataset[*rows], "\n")] = 0; // Remove newline character
        (*rows)++;
    }
    fclose(file);
    return 0;
}

// Function to tokenize a string and store it in an array
void tokenize(char *string, char tokens[MAX_FEATURES][20], int *token_count) {
    char *token = strtok(string, ",");
    *token_count = 0;
    while (token != NULL && *token_count < MAX_FEATURES) {
        strcpy(tokens[*token_count], token);
        (*token_count)++;
        token = strtok(NULL, ",");
    }
}

// Function to display the dataset
void displayDataset(char dataset[MAX_DATAPOINTS][MAX_FEATURES], int rows) {
    printf("Dataset:\n");
    for (int i = 0; i < rows; i++) {
        printf("%s\n", dataset[i]);
    }
}

// Function to perform simple data mining by counting occurrences of each feature
void countFeatures(char dataset[MAX_DATAPOINTS][MAX_FEATURES], int rows) {
    int feature_count[MAX_FEATURES] = {0};
    char unique_features[MAX_FEATURES][20];
    int unique_count = 0;

    for (int i = 0; i < rows; i++) {
        char tokens[MAX_FEATURES][20];
        int token_count;

        tokenize(dataset[i], tokens, &token_count);
        
        for (int j = 0; j < token_count; j++) {
            int found = 0;
            for (int k = 0; k < unique_count; k++) {
                if (strcmp(tokens[j], unique_features[k]) == 0) {
                    feature_count[k]++;
                    found = 1;
                    break;
                }
            }
            if (!found) {
                strcpy(unique_features[unique_count], tokens[j]);
                feature_count[unique_count]++;
                unique_count++;
            }
        }
    }

    printf("\nFeature Counts:\n");
    for (int i = 0; i < unique_count; i++) {
        printf("%s: %d\n", unique_features[i], feature_count[i]);
    }
}

// Function to clean the dataset (remove empty lines)
void cleanDataset(char dataset[MAX_DATAPOINTS][MAX_FEATURES], int *rows) {
    int new_count = 0;
    for (int i = 0; i < *rows; i++) {
        if (strcmp(dataset[i], "") != 0) {
            strcpy(dataset[new_count], dataset[i]);
            new_count++;
        }
    }
    *rows = new_count;
}

// The Harvesting Function
void harvestData(char dataset[MAX_DATAPOINTS][MAX_FEATURES], int rows) {
    printf("\nHarvesting Data:\n");
    for (int i = 0; i < rows; i++) {
        printf("Harvest data point %d: %s\n", i + 1, dataset[i]);
    }
}

// The Main function
int main() {
    char dataset[MAX_DATAPOINTS][MAX_FEATURES];
    int rows = 0;

    // Read the dataset
    if (readDataset(dataset, &rows) == -1) {
        return EXIT_FAILURE;
    }

    // Clean the dataset
    cleanDataset(dataset, &rows);

    // Display the dataset
    displayDataset(dataset, rows);

    // Count features in the dataset
    countFeatures(dataset, rows);

    // Harvest the data points
    harvestData(dataset, rows);

    return EXIT_SUCCESS;
}