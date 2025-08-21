//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_FIELDS 100

// Function prototype to parse a line into fields
void parseCSVLine(char *line, char *fields[], int *fieldCount);

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    char *fields[MAX_FIELDS];
    int fieldCount;
    
    // Open CSV file for reading
    file = fopen("data.csv", "r");
    if (!file) {
        perror("Error opening file");
        return EXIT_FAILURE;
    }

    printf("CSV Reader:\n");
    printf("Reading the contents of 'data.csv'...\n");

    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        // Display obtaining line
        printf("Processing Line: %s", line);
        
        // Parse the line into fields
        parseCSVLine(line, fields, &fieldCount);
        
        // Display fields obtained
        for (int i = 0; i < fieldCount; i++) {
            printf("Field %d: %s\n", i + 1, fields[i]);
            free(fields[i]);  // Free memory allocated for each field
        }
        printf("\n");
    }

    // Close the file
    fclose(file);
    printf("Finished reading the CSV file.\n");
    
    return EXIT_SUCCESS;
}

// Function to parse a CSV line
void parseCSVLine(char *line, char *fields[], int *fieldCount) {
    char *token;
    int count = 0;

    // Trim newline character if present
    line[strcspn(line, "\n")] = 0;

    // Get the first token
    token = strtok(line, ",");
    
    // Loop through the rest of the tokens
    while (token != NULL) {
        fields[count] = malloc(strlen(token) + 1); // Allocate memory for field
        if (fields[count] != NULL) {
            strcpy(fields[count], token); // Copy the token to fields
            count++;
        } else {
            printf("Memory allocation failed\n");
            exit(EXIT_FAILURE); // Exit if memory allocation fails
        }
        token = strtok(NULL, ",");
    }

    *fieldCount = count; // Update the count of fields
}