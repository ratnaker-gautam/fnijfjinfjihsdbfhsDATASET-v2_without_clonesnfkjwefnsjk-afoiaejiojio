//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define LOG_FILE "system.log"
#define MAX_LINE_LENGTH 256
#define TIMESTAMP_LENGTH 20

void get_current_time(char *buffer) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, TIMESTAMP_LENGTH, "%Y-%m-%d %H:%M:%S", tm_info);
}

void log_event(const char *event) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file == NULL) {
        fprintf(stderr, "ERROR: Could not open log file.\n");
        exit(EXIT_FAILURE);
    }

    char timestamp[TIMESTAMP_LENGTH];
    get_current_time(timestamp);
    fprintf(file, "[%s] %s\n", timestamp, event);
    fclose(file);
}

void paranoid_check(const char *line) {
    // Check for suspicious patterns in the log line
    if (strstr(line, "ERROR") != NULL) {
        log_event("Detected an ERROR in logs - considered suspicious!");
    }
    if (strstr(line, "WARNING") != NULL) {
        log_event("WARNING found - potential security breach detected!");
    }
    if (strstr(line, "failed") != NULL) {
        log_event("Login failure noted - unauthorized access attempt?");
    }
    if (strstr(line, "attempt") != NULL) {
        log_event("An attempt detected - remain vigilant!");
    }
}

void read_logs() {
    FILE *file = fopen(LOG_FILE, "r");
    if (file == NULL) {
        log_event("ERROR: Could not read log file.");
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        paranoid_check(line);
    }
    fclose(file);
}

void create_log_example() {
    log_event("System boot successful");
    log_event("User admin logged in");
    log_event("Configuration update applied successfully");
    log_event("WARNING: High memory usage detected");
    log_event("User test failed to log in");
    log_event("User test attempted to access restricted area");
}

int main() {
    // Initialize the log by creating an example
    create_log_example();

    // Read and analyze the logs for paranoid purposes
    read_logs();

    // Inform the user about the end of the log analysis
    log_event("Log analysis complete. Review logs for suspicious activities.");
    
    return EXIT_SUCCESS;
}