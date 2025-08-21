//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LEVEL_LENGTH 6 // For storing "ERROR", "WARN", "INFO"

// Function to analyze the logs and count occurrences of each log level
void analyze_log(const char *filename) {
    FILE *file = fopen(filename, "r");
    
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    int info_count = 0, warn_count = 0, error_count = 0;

    // Read each line from the log file
    while (fgets(line, sizeof(line), file)) {
        if (strstr(line, "INFO")) {
            info_count++;
        } else if (strstr(line, "WARN")) {
            warn_count++;
        } else if (strstr(line, "ERROR")) {
            error_count++;
        }
    }

    fclose(file);

    // Display the results
    printf("Log Analysis Report:\n");
    printf("====================\n");
    printf("INFO occurrences: %d\n", info_count);
    printf("WARN occurrences: %d\n", warn_count);
    printf("ERROR occurrences: %d\n", error_count);
    
    // Calculate and display the percentage of each log level
    int total_logs = info_count + warn_count + error_count;
    if (total_logs > 0) {
        printf("\nPercentage of logs:\n");
        printf("INFO: %.2f%%\n", (double)info_count / total_logs * 100);
        printf("WARN: %.2f%%\n", (double)warn_count / total_logs * 100);
        printf("ERROR: %.2f%%\n", (double)error_count / total_logs * 100);
    } else {
        printf("No logs found in the file.\n");
    }
}

// Function to display the usage of the program
void print_usage(const char *program_name) {
    printf("Usage: %s <log_filename>\n", program_name);
    printf("Analyzes the specified log file and prints the count of INFO, WARN, and ERROR levels.\n");
}

// Main function
int main(int argc, char *argv[]) {
    // Check if the user provided a filename
    if (argc != 2) {
        print_usage(argv[0]);
        return EXIT_FAILURE;
    }

    // Get the log filename from command line arguments
    const char *log_filename = argv[1];
    
    analyze_log(log_filename);
    
    return EXIT_SUCCESS;
}