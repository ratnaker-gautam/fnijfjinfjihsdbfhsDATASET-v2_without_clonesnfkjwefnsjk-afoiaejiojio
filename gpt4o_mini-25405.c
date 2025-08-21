//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMN 100

// Struct to hold CSV data
typedef struct {
    char **data;  // Pointer to hold a dynamic 2D array of strings
    int rows;     // Number of rows in CSV
    int cols;     // Number of columns in CSV
} CSVData;

// Function to allocate memory for CSVData
CSVData* createCSVData(int rows, int cols) {
    CSVData *csvData = malloc(sizeof(CSVData));
    csvData->rows = rows;
    csvData->cols = cols;
    csvData->data = malloc(rows * sizeof(char*));
    
    for (int i = 0; i < rows; i++) {
        csvData->data[i] = malloc(cols * sizeof(char *)); 
        for (int j = 0; j < cols; j++) {
            csvData->data[i][j] = malloc(MAX_LINE_LENGTH * sizeof(char));
        }
    }
    return csvData;
}

// Function to free the memory allocated for CSVData
void freeCSVData(CSVData *csvData) {
    for (int i = 0; i < csvData->rows; i++) {
        for (int j = 0; j < csvData->cols; j++) {
            free(csvData->data[i][j]);
        }
        free(csvData->data[i]);
    }
    free(csvData->data);
    free(csvData);
}

// Function to read CSV file and load data into CSVData struct
int readCSV(const char *filename, CSVData *csvData) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    int row = 0;

    while (fgets(line, sizeof(line), file) && row < csvData->rows) {
        char *token = strtok(line, ",");
        int col = 0;

        while (token != NULL && col < csvData->cols) {
            strncpy(csvData->data[row][col], token, MAX_LINE_LENGTH);
            token = strtok(NULL, ",");
            col++;
        }
        row++;
    }

    fclose(file);
    return 0;
}

// Function to print the CSV data
void printCSVData(CSVData *csvData) {
    for (int i = 0; i < csvData->rows; i++) {
        for (int j = 0; j < csvData->cols; j++) {
            printf("%s", csvData->data[i][j]);
            if (j < csvData->cols - 1) {
                printf(", ");
            }
        }
        printf("\n");
    }
}

// Function to count the number of columns in the header
int countColumns(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    char line[MAX_LINE_LENGTH];
    if (fgets(line, sizeof(line), file)) {
        int count = 0;
        char *token = strtok(line, ",");
        while (token != NULL) {
            count++;
            token = strtok(NULL, ",");
        }
        fclose(file);
        return count;
    }

    fclose(file);
    return 0;
}

// Function to count the total number of rows in the file
int countRows(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        return -1;
    }

    int count = 0;
    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        count++;
    }
    fclose(file);
    return count;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <csvfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    int cols = countColumns(argv[1]);
    int rows = countRows(argv[1]);

    if (cols < 0 || rows < 0) {
        return EXIT_FAILURE;
    }

    CSVData *csvData = createCSVData(rows, cols);
    if (readCSV(argv[1], csvData) == -1) {
        freeCSVData(csvData);
        return EXIT_FAILURE;
    }

    printf("Reading CSV data:\n");
    printCSVData(csvData);

    freeCSVData(csvData);
    return EXIT_SUCCESS;
}