//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINES 1024
#define MAX_COLUMNS 1000
#define DELIMITER ","

// Struct to hold CSV data
typedef struct {
    char *data[MAX_COLUMNS];
    int columns;
} CsvRow;

typedef struct {
    CsvRow *rows;
    int totalRows;
} CsvData;

// Function prototypes
CsvData* readCsv(const char* filename);
void freeCsvData(CsvData* csvData);
void printCsv(CsvData* csvData);

int main() {
    const char *filename = "data.csv"; // Specify your CSV file
    CsvData *csvData = readCsv(filename);

    if (csvData == NULL) {
        fprintf(stderr, "Error: Unable to read CSV file.\n");
        return 1;
    }

    printCsv(csvData);
    freeCsvData(csvData);
    return 0;
}

// Read CSV file into CsvData structure
CsvData* readCsv(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return NULL;
    }

    CsvData *csvData = malloc(sizeof(CsvData));
    csvData->rows = malloc(MAX_LINES * sizeof(CsvRow));
    csvData->totalRows = 0;

    char line[1024];
    while (fgets(line, sizeof(line), file)) {
        CsvRow *currentRow = &csvData->rows[csvData->totalRows];
        currentRow->columns = 0;

        char *token = strtok(line, DELIMITER);
        while (token != NULL) {
            currentRow->data[currentRow->columns] = malloc(strlen(token) + 1);
            strcpy(currentRow->data[currentRow->columns], token);

            currentRow->columns++;
            token = strtok(NULL, DELIMITER);
        }
        csvData->totalRows++;
    }

    fclose(file);
    return csvData;
}

// Free the memory allocated for CsvData structure
void freeCsvData(CsvData* csvData) {
    for (int i = 0; i < csvData->totalRows; i++) {
        for (int j = 0; j < csvData->rows[i].columns; j++) {
            free(csvData->rows[i].data[j]);
        }
    }
    free(csvData->rows);
    free(csvData);
}

// Print CSV data to the console
void printCsv(CsvData* csvData) {
    for (int i = 0; i < csvData->totalRows; i++) {
        CsvRow currentRow = csvData->rows[i];
        for (int j = 0; j < currentRow.columns; j++) {
            printf("%s", currentRow.data[j]);
            if (j < currentRow.columns - 1) {
                printf(" | "); // Delimiter for readability
            }
        }
        printf("\n");
    }
}