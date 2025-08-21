//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Function to read a CSV file and process its contents
void readCSV(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("Could not open file %s for reading.\n", filename);
        return;
    }

    char line[1024];  // Buffer to hold each line of the CSV
    int lineNumber = 0;

    // Read each line from the CSV file
    while (fgets(line, sizeof(line), file)) {
        lineNumber++;
        char *token = strtok(line, ",");
        int columnCount = 0;

        // Print header line or an arbitrary column with enthusiasm!
        printf("Line %d: ", lineNumber);
        
        while (token) {
            // Print each token with some flair
            printf("Column %d: \"%s\"  ", columnCount + 1, token);
            token = strtok(NULL, ",");
            columnCount++;
        }
        // Newline for better readability
        printf("\n");
    }

    fclose(file);
    printf("Successfully read the CSV file: %s! 🎉\n", filename);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <filename.csv>\n", argv[0]);
        return EXIT_FAILURE;
    }

    // Get the filename from command line arguments
    const char *filename = argv[1];
    printf("Let's start reading the marvelous CSV file: %s!\n", filename);
    
    // Read the CSV contents
    readCSV(filename);

    printf("Thanks for joining this CSV-reading adventure! 🌟\n");
    return EXIT_SUCCESS;
}

// Function to prompt for CSV file and read
void promptForCSVFile() {
    char filename[256];
    printf("Please enter the name of the CSV file to read (with .csv extension): ");
    scanf("%s", filename);
    readCSV(filename);
}