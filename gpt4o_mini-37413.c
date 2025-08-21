//GPT-4o-mini DATASET v1.0 Category: Building a CSV Reader ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_COLUMNS 100

void read_csv(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    // Check if the file opened successfully
    if (file == NULL) {
        printf("Oops! Could not open the file %s for reading.\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int line_number = 0;

    printf("🎉 Hooray! We are reading the CSV file: %s 🎉\n", filename);
    
    // Read each line from the file
    while (fgets(line, sizeof(line), file)) {
        line_number++;
        
        printf("Processing line %d: ", line_number);
        
        char *token;
        char *columns[MAX_COLUMNS];
        int column_count = 0;

        // Split line into columns based on comma delimiter
        token = strtok(line, ",");
        while (token != NULL) {
            columns[column_count++] = strdup(token);  // Duplicate the token!

            // Check if we exceed MAX_COLUMNS
            if (column_count >= MAX_COLUMNS) {
                printf("Error: Exceeded maximum columns on line %d\n", line_number);
                break;
            }

            token = strtok(NULL, ",");
        }

        // Display the columns
        for (int i = 0; i < column_count; i++) {
            printf("Column %d: %s", i + 1, columns[i]);
            free(columns[i]);  // Free dynamically allocated memory
        }
        
        printf("\n");
    }

    fclose(file);
    printf("🎊 Finished reading the CSV file! 🎊\n");
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("🚨 Error: Please provide the CSV filename as a command-line argument! 🚨\n");
        return 1;
    }

    const char *filename = argv[1];
    read_csv(filename);
    
    return 0;
}