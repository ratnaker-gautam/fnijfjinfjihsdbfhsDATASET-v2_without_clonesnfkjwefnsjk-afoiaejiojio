//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LEN 1024
#define MAX_LINE_LEN 256

// Structure to store log data
typedef struct log_entry {
    char timestamp[20];
    char message[MAX_LINE_LEN];
} log_entry_t;

// Function to parse log file and print summary
void analyze_log(const char* log_file) {
    // Initialize log entry structure
    log_entry_t current_entry;

    // Open log file and read line by line
    FILE* log_fp = fopen(log_file, "r");
    if (log_fp == NULL) {
        perror("Error opening log file");
        return;
    }

    // Iterate through log file lines
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, log_fp) != NULL) {
        // Extract timestamp and message from line
        strcpy(current_entry.timestamp, line);
        current_entry.message[strcspn(line, "\n")] = '\0';

        // Print log entry
        printf("%s - %s\n", current_entry.timestamp, current_entry.message);
    }

    // Close log file
    fclose(log_fp);
}

int main() {
    // Example usage of analyze_log function
    analyze_log("example_log.txt");

    // Sleep for 5 seconds to give user time to read output
    sleep(5);

    return 0;
}