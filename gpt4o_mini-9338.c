//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

// Function to read a CSV file and print its contents
void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(EXIT_FAILURE);
    }
    
    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    while (fgets(line, sizeof(line), file)) {
        // Increment line number
        line_number++;
        
        // Process the line
        char *token;
        char *columns[MAX_COLUMNS];
        int column_count = 0;

        // Split the line by comma
        token = strtok(line, ",");
        while (token != NULL && column_count < MAX_COLUMNS) {
            // Trim whitespace
            char *trimmed_token = token;
            while (*trimmed_token == ' ') trimmed_token++;
            columns[column_count] = strdup(trimmed_token); // Duplicate the token
            column_count++;
            token = strtok(NULL, ",");
        }

        // Print the processed line (with columns)
        printf("Line %d: ", line_number);
        for (int i = 0; i < column_count; i++) {
            printf("Column %d: '%s' ", i + 1, columns[i]);
            free(columns[i]); // Free the duplicated token
        }
        printf("\n");
    }

    fclose(file);
}

// Main function to take filename from command line
int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Error: Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    // Filename to read
    const char *filename = argv[1];
    
    // Debugging message
    fprintf(stderr, "Debug: Attempting to read CSV file: %s\n", filename);
    
    // Call the CSV reader function
    read_csv(filename);

    // Conclusion message
    fprintf(stderr, "Debug: Finished processing file: %s\n", filename);
    
    return 0;
}