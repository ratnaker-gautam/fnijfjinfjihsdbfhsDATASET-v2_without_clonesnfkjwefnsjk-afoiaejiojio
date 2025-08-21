//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function to read and parse a CSV file
void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    
    while (fgets(line, sizeof(line), file)) {
        // Tokenize the line into fields based on the comma delimiter
        char *token = strtok(line, ",");
        int fieldCount = 0;

        while (token) {
            fields[fieldCount++] = token;
            token = strtok(NULL, ",");
        }

        // Print the fields for demonstration purposes
        printf("Parsed line:\n");
        for (int i = 0; i < fieldCount; i++) {
            printf("Field %d: %s", i + 1, fields[i]);
        }
        printf("\n");
    }

    fclose(file);
}

// Function to write sample data to a CSV file
void writeSampleCSV(const char *filename) {
    FILE *file = fopen(filename, "w");
    if (!file) {
        perror("Could not open file");
        exit(EXIT_FAILURE);
    }

    fprintf(file, "Name, Age, Occupation\n");
    fprintf(file, "Alice, 30, Engineer\n");
    fprintf(file, "Bob, 25, Designer\n");
    fprintf(file, "Charlie, 35, Teacher\n");
    fprintf(file, "Diana, 28, Doctor\n");

    fclose(file);
}

int main() {
    const char *filename = "sample.csv";

    // Create a sample CSV file
    writeSampleCSV(filename);
    printf("Sample CSV file '%s' created successfully.\n", filename);

    // Read the CSV file
    readCSV(filename);
    
    return EXIT_SUCCESS;
}