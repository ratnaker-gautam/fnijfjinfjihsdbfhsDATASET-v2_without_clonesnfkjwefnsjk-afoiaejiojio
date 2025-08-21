//Falcon2-11B DATASET v1.0 Category: Log analysis ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Function to analyze log file
void analyze_log(char *log_file) {
    // Open log file
    FILE *log_file_ptr = fopen(log_file, "r");
    if (log_file_ptr == NULL) {
        printf("Error opening log file: %s\n", log_file);
        exit(1);
    }

    // Initialize variables
    int total_lines = 0;
    int total_errors = 0;

    // Read log file line by line
    char line[1000];
    while (fgets(line, sizeof(line), log_file_ptr)) {
        total_lines++;

        // Check for error messages
        if (strstr(line, "ERROR")!= NULL) {
            total_errors++;
        }
    }

    // Close log file
    fclose(log_file_ptr);

    // Print analysis results
    printf("Log file analysis:\n");
    printf("Total lines: %d\n", total_lines);
    printf("Total errors: %d\n", total_errors);
}

int main() {
    // Get log file name from user
    char log_file_name[100];
    printf("Enter log file name: ");
    fgets(log_file_name, sizeof(log_file_name), stdin);
    log_file_name[strcspn(log_file_name, "\n")] = '\0';

    // Analyze log file
    analyze_log(log_file_name);

    return 0;
}