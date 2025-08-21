//Falcon-180B DATASET v1.0 Category: Building a CSV Reader ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROWS 1000
#define MAX_COLS 100
#define MAX_CELL_SIZE 1000

// Function to read a CSV file and store its contents in a 2D array
void readCSV(char* filename, char*** data, int* numRows, int* numCols) {
    // Open the CSV file
    FILE* fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: could not open file '%s'\n", filename);
        exit(1);
    }

    // Read the first line to determine the number of columns
    char line[MAX_CELL_SIZE];
    fgets(line, MAX_CELL_SIZE, fp);
    int numTokens = strlen(line) - 1; // Exclude newline character
    if (numTokens == 0) {
        printf("Error: empty file or invalid format\n");
        exit(1);
    }
    *numCols = numTokens;

    // Allocate memory for the 2D array
    *data = (char**) malloc(*numCols * sizeof(char*));
    for (int i = 0; i < *numCols; i++) {
        (*data)[i] = (char*) malloc(MAX_CELL_SIZE);
    }

    // Read the remaining lines and fill the 2D array
    int numRowsRead = 0;
    while (fgets(line, MAX_CELL_SIZE, fp)!= NULL) {
        if (numRowsRead >= MAX_ROWS) {
            printf("Error: too many rows in file\n");
            exit(1);
        }
        int numTokensInRow = strlen(line) - 1; // Exclude newline character
        if (numTokensInRow!= *numCols) {
            printf("Error: inconsistent number of columns in row %d\n", numRowsRead + 1);
            exit(1);
        }
        for (int i = 0; i < numTokensInRow; i++) {
            strcpy((*data)[i], line + i);
        }
        numRowsRead++;
    }
    fclose(fp);

    // Resize the 2D array to fit the actual number of rows
    if (numRowsRead < *numCols) {
        (*numRows) = numRowsRead;
    } else {
        (*numRows) = *numCols;
    }
    *data = (char**) realloc(*data, *numRows * sizeof(char*));

    // Print the contents of the 2D array
    printf("CSV file contents:\n");
    for (int i = 0; i < *numRows; i++) {
        for (int j = 0; j < *numCols; j++) {
            printf("%s ", (*data)[j]);
        }
        printf("\n");
    }
}

// Function to free the memory allocated for the 2D array
void freeCSVData(char** data, int numRows, int numCols) {
    for (int i = 0; i < numCols; i++) {
        free(data[i]);
    }
    free(data);
}

// Main function to call the readCSV and freeCSVData functions
int main() {
    char* filename = "example.csv";
    char** data;
    int numRows, numCols;

    readCSV(filename, &data, &numRows, &numCols);

    freeCSVData(data, numRows, numCols);

    return 0;
}