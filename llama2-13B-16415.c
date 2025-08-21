//LLAMA2-13B DATASET v1.0 Category: Log analysis ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LEN 1024
#define MAX_LINE_LEN 256

// Structure to hold log data
typedef struct {
    char *message;
    time_t timestamp;
} log_entry_t;

// Function to parse log file
void parse_log(char *log_file) {
    // Open log file
    FILE *log_fp = fopen(log_file, "r");
    if (!log_fp) {
        printf("Error: Unable to open log file %s\n", log_file);
        return;
    }

    // Read log file line by line
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, log_fp)) {
        // Tokenize line
        char *token = strtok(line, "\t");
        char *message = token;
        time_t timestamp = strtok(NULL, "\n");

        // Create log entry structure
        log_entry_t log_entry;
        log_entry.message = message;
        log_entry.timestamp = timestamp;

        // Print log entry
        printf("[%s] %s\n", ctime(timestamp), log_entry.message);
    }

    // Close log file
    fclose(log_fp);
}

int main() {
    // Parse log file
    parse_log("example_log.txt");

    return 0;
}