//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function Declarations
void parseCSVLine(char *line, char **fields, int *fieldCount);
void displayCSVData(const char *filename);

int main() {
    const char *filename = "data.csv"; // Name of the CSV file
    displayCSVData(filename);
    return 0;
}

// Function to parse a single line of CSV
void parseCSVLine(char *line, char **fields, int *fieldCount) {
    char *token;
    *fieldCount = 0;

    // Tokenize the line using ',' as a delimiter
    token = strtok(line, ",");
    while (token != NULL) {
        fields[*fieldCount] = token; // Store pointer to field
        (*fieldCount)++;
        token = strtok(NULL, ",");
    }
}

// Function to read and display the CSV data
void displayCSVData(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int fieldCount;

    printf("CSV Data from %s:\n", filename);
    printf("---------------------------------------\n");

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        // Remove newline character at the end if present
        line[strcspn(line, "\n")] = 0;

        // Parse the line into fields
        parseCSVLine(line, fields, &fieldCount);

        // Display the fields
        for (int i = 0; i < fieldCount; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
        }
        printf("---------------------------------------\n");
    }

    // Close the file
    fclose(file);
}