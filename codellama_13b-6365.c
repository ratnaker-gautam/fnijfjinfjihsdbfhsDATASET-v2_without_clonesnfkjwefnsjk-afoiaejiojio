//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: medieval
/*
 * A medieval C Log analysis program
 *
 * This program reads a log file and analyzes the contents.
 *
 * Usage:
 *      ./medieval_log_analysis <log_file>
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LENGTH 1024

int main(int argc, char *argv[]) {
    // Check if a log file is provided as argument
    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return 1;
    }

    // Open the log file
    FILE *log_file = fopen(argv[1], "r");
    if (log_file == NULL) {
        printf("Error opening log file: %s\n", argv[1]);
        return 1;
    }

    // Initialize variables
    char log_line[MAX_LOG_LENGTH];
    int error_count = 0;
    int warning_count = 0;

    // Read each line of the log file
    while (fgets(log_line, MAX_LOG_LENGTH, log_file) != NULL) {
        // Check if the line contains an error
        if (strstr(log_line, "error") != NULL) {
            error_count++;
        }

        // Check if the line contains a warning
        if (strstr(log_line, "warning") != NULL) {
            warning_count++;
        }
    }

    // Print the results
    printf("Error count: %d\n", error_count);
    printf("Warning count: %d\n", warning_count);

    // Close the log file
    fclose(log_file);

    return 0;
}