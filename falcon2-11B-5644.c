//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Function to analyze the log file
void analyzeLog(char* log_file) {

    // Open the log file for reading
    FILE *fp = fopen(log_file, "r");
    if (fp == NULL) {
        printf("Could not open log file: %s\n", log_file);
        return;
    }

    // Create a buffer for reading the log file
    char buffer[1000];
    char* token;

    // Initialize variables
    int count = 0;
    int error_count = 0;

    // Read the log file line by line
    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {

        // Check if the line starts with "ERROR"
        if (strncmp(buffer, "ERROR", 4) == 0) {
            error_count++;
        }

        // Check if the line starts with "WARNING"
        else if (strncmp(buffer, "WARNING", 6) == 0) {
            // Do something with the line
        }

        // Check if the line starts with "INFO"
        else if (strncmp(buffer, "INFO", 4) == 0) {
            // Do something with the line
        }

        // Check if the line starts with "DEBUG"
        else if (strncmp(buffer, "DEBUG", 5) == 0) {
            // Do something with the line
        }

        // Check if the line starts with "VERBOSE"
        else if (strncmp(buffer, "VERBOSE", 7) == 0) {
            // Do something with the line
        }

        // Check if the line starts with "OTHER"
        else if (strncmp(buffer, "OTHER", 5) == 0) {
            // Do something with the line
        }
    }

    // Close the log file
    fclose(fp);

    // Print the results
    printf("Total number of error messages: %d\n", error_count);
    printf("Total number of info messages: %d\n", count - error_count);
}

int main() {
    char* log_file = "example.log";
    analyzeLog(log_file);
    return 0;
}