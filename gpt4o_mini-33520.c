//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define max sizes for CSV reading
#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Structure to hold CSV data
typedef struct {
    char **fields;
    int numFields;
} CsvRow;

// Function prototypes
CsvRow* parseCsvLine(char *line);
void freeCsvRow(CsvRow *row);
void printCsvRow(CsvRow *row);

// Main function to read CSV and demonstrate functionality
int main() {
    // File pointer
    FILE *file;
    // Allocate memory for a line and CSV row structure
    char line[MAX_LINE_LENGTH];
    CsvRow *row;

    // Open the CSV file
    file = fopen("input.csv", "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file\n");
        return EXIT_FAILURE;
    }

    // Read lines from the CSV file
    while (fgets(line, sizeof(line), file)) {
        row = parseCsvLine(line);
        // Check if the row was parsed successfully
        if (row != NULL) {
            // Print the parsed row
            printCsvRow(row);
            // Free the allocated memory for the row
            freeCsvRow(row);
        } else {
            fprintf(stderr, "Failed to parse line: %s\n", line);
        }
    }

    // Close the file
    fclose(file);
    return EXIT_SUCCESS;
}

// Function to parse a CSV line into a CsvRow structure
CsvRow* parseCsvLine(char *line) {
    CsvRow *row = malloc(sizeof(CsvRow));
    if (row == NULL) {
        fprintf(stderr, "Memory allocation failure\n");
        return NULL;
    }
    
    // Initialize fields
    row->fields = malloc(MAX_FIELDS * sizeof(char *));
    if (row->fields == NULL) {
        free(row);
        fprintf(stderr, "Memory allocation failure\n");
        return NULL;
    }
    
    char *token;
    int fieldIndex = 0;
    
    // Tokenize the line
    token = strtok(line, ",\n");
    while (token != NULL && fieldIndex < MAX_FIELDS) {
        row->fields[fieldIndex] = malloc(strlen(token) + 1);
        if (row->fields[fieldIndex] == NULL) {
            for (int i = 0; i < fieldIndex; i++) {
                free(row->fields[i]);
            }
            free(row->fields);
            free(row);
            fprintf(stderr, "Memory allocation failure\n");
            return NULL;
        }
        strcpy(row->fields[fieldIndex], token);
        fieldIndex++;
        token = strtok(NULL, ",\n");
    }
    
    // Set number of fields parsed
    row->numFields = fieldIndex;
    return row;
}

// Function to free a CsvRow
void freeCsvRow(CsvRow *row) {
    for (int i = 0; i < row->numFields; i++) {
        free(row->fields[i]);
    }
    free(row->fields);
    free(row);
}

// Function to print the fields of a CsvRow
void printCsvRow(CsvRow *row) {
    for (int i = 0; i < row->numFields; i++) {
        printf("Field %d: %s\n", i + 1, row->fields[i]);
    }
    printf("\n");
}