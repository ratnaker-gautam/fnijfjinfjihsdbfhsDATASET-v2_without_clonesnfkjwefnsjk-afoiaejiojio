//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function prototypes
void parseCSVLine(char *line, char **fields);
void printFields(char **fields, int fieldCount);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];

    // Open the CSV file
    file = fopen("data.csv", "r");
    if (file == NULL) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    // Read each line of the CSV file
    while (fgets(line, sizeof(line), file)) {
        // Remove the newline character from the end of the line
        line[strcspn(line, "\n")] = 0;

        // Parse the line into fields
        parseCSVLine(line, fields);

        // Print the parsed fields
        printFields(fields, MAX_FIELDS);
    }

    // Clean up
    fclose(file);
    return EXIT_SUCCESS;
}

// Parses a CSV line into fields
void parseCSVLine(char *line, char **fields) {
    int fieldCount = 0;
    char *token = strtok(line, ",");

    while (token != NULL && fieldCount < MAX_FIELDS) {
        fields[fieldCount] = malloc(strlen(token) + 1); // Allocate memory for the field
        if (fields[fieldCount] != NULL) {
            strcpy(fields[fieldCount], token); // Copy the token to fields
        }
        fieldCount++;
        token = strtok(NULL, ",");
    }

    fields[fieldCount] = NULL; // NULL terminate the array of fields
}

// Prints the parsed fields
void printFields(char **fields, int maxFields) {
    printf("Parsed Fields:\n");
    for (int i = 0; fields[i] != NULL && i < maxFields; i++) {
        printf("Field %d: %s\n", i, fields[i]);
        free(fields[i]); // Free the allocated memory for the field
    }
    printf("\n");
}