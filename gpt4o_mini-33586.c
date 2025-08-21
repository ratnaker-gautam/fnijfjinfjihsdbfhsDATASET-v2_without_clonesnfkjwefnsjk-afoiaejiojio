//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "application.log"
#define MAX_LINE_LENGTH 256

// Function to get the current timestamp as a string
char* get_current_timestamp() {
    time_t now;
    time(&now);
    return ctime(&now);  // Convert to local time string
}

// Function to write a log entry to the log file
void write_log(const char *log_message) {
    FILE *log_file = fopen(LOG_FILE, "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        return;
    }

    fprintf(log_file, "%s: %s\n", get_current_timestamp(), log_message);
    fclose(log_file);
}

// Function to analyze the log file and summarize activity counts
void analyze_logs() {
    FILE *log_file = fopen(LOG_FILE, "r");
    if (log_file == NULL) {
        perror("Failed to open log file for analysis");
        return;
    }

    char line[MAX_LINE_LENGTH];
    int info_count = 0;
    int warning_count = 0;
    int error_count = 0;

    // Read each line and count the severity levels
    while (fgets(line, sizeof(line), log_file)) {
        if (strstr(line, "INFO") != NULL) {
            info_count++;
        } else if (strstr(line, "WARNING") != NULL) {
            warning_count++;
        } else if (strstr(line, "ERROR") != NULL) {
            error_count++;
        }
    }

    printf("Log Analysis Summary:\n");
    printf("INFO messages: %d\n", info_count);
    printf("WARNING messages: %d\n", warning_count);
    printf("ERROR messages: %d\n", error_count);

    fclose(log_file);
}

// Sample function representing application operation
void perform_application_operation() {
    write_log("INFO: Starting the operation.");

    // Simulating different actions with log entries
    write_log("INFO: Performing step 1.");
    
    // Simulated warning
    write_log("WARNING: Step 2 took longer than expected.");

    // Simulated error
    write_log("ERROR: Step 3 failed due to unknown error.");

    write_log("INFO: Operation completed.");
}

int main() {
    printf("Welcome to the Log Analysis Application!\n");
    
    // Perform some application operation
    perform_application_operation();

    // Invoke log analysis
    analyze_logs();
    
    return 0;
}