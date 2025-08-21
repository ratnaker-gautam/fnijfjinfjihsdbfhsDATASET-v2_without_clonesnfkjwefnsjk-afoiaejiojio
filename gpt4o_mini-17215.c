//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a CSV file and print its contents
void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        fprintf(stderr, "Could not open file %s for reading.\n", filename);
        exit(EXIT_FAILURE);
    }

    char line[1024];
    int lineNumber = 0;

    // Read the file line by line
    while (fgets(line, sizeof(line), file)) {
        lineNumber++;
        // Remove trailing newline character
        line[strcspn(line, "\n")] = 0;

        printf("Line %d: ", lineNumber);
        
        // Tokenizing the line into fields
        char *token = strtok(line, ",");
        int fieldCount = 0;

        while (token != NULL) {
            // Print the token (field)
            printf("Field %d: %s ", fieldCount + 1, token);
            fieldCount++;
            token = strtok(NULL, ",");
        }
        printf("\n");
    }

    fclose(file);
}

int main(int argc, char *argv[]) {
    // Check if the user has provided a filename
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *filename = argv[1];
    printf("Reading CSV file: %s\n", filename);
    
    // Call the function to read and display the CSV contents
    readCSV(filename);

    return 0;
}