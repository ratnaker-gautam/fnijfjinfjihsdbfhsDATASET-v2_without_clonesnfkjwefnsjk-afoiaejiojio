//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

void parseCSVLine(char *line, char **columns) {
    char *token;
    int index = 0;

    // Start tokenizing the line using comma as the delimiter
    token = strtok(line, ",");
    
    while (token != NULL && index < MAX_COLUMNS) {
        columns[index++] = token;
        token = strtok(NULL, ",");
    }
    
    // Mark the end of the column list
    columns[index] = NULL;
}

void readCSVFile(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    char *columns[MAX_COLUMNS];

    // Read each line until end of file
    while (fgets(line, sizeof(line), file)) {
        // Remove trailing newline character if it exists
        line[strcspn(line, "\n")] = 0;

        // Parse the line and store the columns
        parseCSVLine(line, columns);
        
        // Display the retrieved columns
        printf("Retrieved columns:\n");
        for (int i = 0; columns[i] != NULL; i++) {
            printf("Column %d: %s\n", i + 1, columns[i]);
        }
        printf("--------------------------\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    // Check if the filename was provided as argument
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <filename.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the CSV filename from arguments
    const char *csvFilename = argv[1];
    
    // Begin the great CSV exploration
    printf("Starting the CSV Reader...\n");
    readCSVFile(csvFilename);
    printf("CSV Reading complete. Farewell!\n");

    return EXIT_SUCCESS;
}