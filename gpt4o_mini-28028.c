//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_ROWS 1000
#define MAX_COLUMNS 100

// Structure to hold a dataset
typedef struct {
    char title[MAX_COLUMNS][50];
    char data[MAX_ROWS][MAX_COLUMNS][50];
    int rows;
    int columns;
} DataSet;

// Function to load data from a CSV file
int load_csv(const char *filename, DataSet *dataset) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    int row = 0;
    
    // Read titles
    if (fgets(dataset->data[row], MAX_LINE_LENGTH, file) != NULL) {
        char *token = strtok(dataset->data[row], ",");
        int col = 0;
        while (token != NULL && col < MAX_COLUMNS) {
            strcpy(dataset->title[col], token);
            token = strtok(NULL, ",");
            col++;
        }
        dataset->columns = col;
        row++;
    }

    // Read the data
    while (fgets(dataset->data[row], MAX_LINE_LENGTH, file) != NULL && row < MAX_ROWS) {
        char *token = strtok(dataset->data[row], ",");
        int col = 0;
        while (token != NULL && col < dataset->columns) {
            strcpy(dataset->data[row][col], token);
            token = strtok(NULL, ",");
            col++;
        }
        row++;
    }
    dataset->rows = row;
    fclose(file);
    return 0;
}

// Function to print the dataset
void print_dataset(const DataSet *dataset) {
    for (int i = 0; i < dataset->columns; i++) {
        printf("%-15s ", dataset->title[i]);
    }
    printf("\n");

    for (int i = 0; i < dataset->rows; i++) {
        for (int j = 0; j < dataset->columns; j++) {
            printf("%-15s ", dataset->data[i][j]);
        }
        printf("\n");
    }
}

// Function to analyze data for a specific column
void analyze_column(const DataSet *dataset, int column_index) {
    if (column_index < 0 || column_index >= dataset->columns) {
        printf("Invalid column index.\n");
        return;
    }
    
    int count = 0;
    char unique_values[MAX_ROWS][50];
    int unique_count = 0;

    // Count unique values
    for (int i = 1; i < dataset->rows; i++) {
        int found = 0;
        for (int j = 0; j < unique_count; j++) {
            if (strcmp(dataset->data[i][column_index], unique_values[j]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            strcpy(unique_values[unique_count], dataset->data[i][column_index]);
            unique_count++;
        }
        count++;
    }

    // Display results
    printf("Analysis of column '%s':\n", dataset->title[column_index]);
    printf("Total entries: %d\n", count);
    printf("Unique entries:\n");
    for (int i = 0; i < unique_count; i++) {
        printf("- %s\n", unique_values[i]);
    }
}

// Main function
int main() {
    DataSet dataset;
    dataset.rows = 0;
    dataset.columns = 0;

    const char *filename = "data.csv"; // Change this to your file path

    if (load_csv(filename, &dataset) == -1) {
        return EXIT_FAILURE;
    }

    print_dataset(&dataset);

    int column_to_analyze = 1; // For example, analyze the second column
    analyze_column(&dataset, column_to_analyze);

    return EXIT_SUCCESS;
}