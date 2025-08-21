//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_TOKEN_LENGTH 100
#define MAX_TOKENS 100

void parseCSVLine(char *line, char tokens[][MAX_TOKEN_LENGTH], int *tokenCount) {
    char *token = strtok(line, ",");
    *tokenCount = 0;

    while (token != NULL) {
        strncpy(tokens[*tokenCount], token, MAX_TOKEN_LENGTH - 1);
        tokens[*tokenCount][MAX_TOKEN_LENGTH - 1] = '\0'; // Ensure null termination
        (*tokenCount)++;
        token = strtok(NULL, ",");
    }
}

void printCSVContents(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    char tokens[MAX_TOKENS][MAX_TOKEN_LENGTH];
    int tokenCount;

    while (fgets(line, sizeof(line), file)) {
        // Remove newline character from line if present
        line[strcspn(line, "\n")] = 0;
        parseCSVLine(line, tokens, &tokenCount);

        for (int i = 0; i < tokenCount; i++) {
            printf("Token %d: %s\n", i + 1, tokens[i]);
        }
        printf("\n");
    }

    fclose(file);
}

void writeCSV(const char *filename, const char data[][MAX_TOKEN_LENGTH], int rows, int columns) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for writing\n", filename);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < columns; j++) {
            fprintf(file, "%s", data[i][j]);
            if (j < columns - 1) {
                fprintf(file, ",");
            }
        }
        fprintf(file, "\n");
    }

    fclose(file);
}

void createSampleCSV(const char *filename) {
    const char data[][MAX_TOKEN_LENGTH] = {
        {"Name"}, {"Age"}, {"Country"},
        {"Alice"}, {"30"}, {"USA"},
        {"Bob"}, {"25"}, {"UK"},
        {"Charlie"}, {"35"}, {"Canada"}
    };
    
    writeCSV(filename, data, 4, 3);
}

int main() {
    const char *csvFilename = "sample.csv";

    // Create a sample CSV file
    createSampleCSV(csvFilename);
    
    // Print the contents of the CSV file
    printf("Contents of %s:\n", csvFilename);
    printCSVContents(csvFilename);

    return 0;
}