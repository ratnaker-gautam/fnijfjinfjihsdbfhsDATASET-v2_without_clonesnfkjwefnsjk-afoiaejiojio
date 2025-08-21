//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LENGTH 1024
#define MAX_LOG_TYPES 3
#define LOG_FILE "application.log"

typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_UNKNOWN
} LogLevel;

const char *log_level_strings[MAX_LOG_TYPES] = { "INFO", "WARN", "ERROR" };

// Function to determine the log level
LogLevel parse_log_level(const char *line) {
    if (strstr(line, log_level_strings[LOG_INFO])) {
        return LOG_INFO;
    } else if (strstr(line, log_level_strings[LOG_WARN])) {
        return LOG_WARN;
    } else if (strstr(line, log_level_strings[LOG_ERROR])) {
        return LOG_ERROR;
    }
    return LOG_UNKNOWN;
}

// Function to analyze the logs
void analyze_logs(FILE *file) {
    char log_line[MAX_LOG_LENGTH];
    int log_counts[MAX_LOG_TYPES] = { 0 };  // To keep track of counts for INFO, WARN, and ERROR

    while (fgets(log_line, sizeof(log_line), file)) {
        LogLevel level = parse_log_level(log_line);
        if (level != LOG_UNKNOWN) {
            log_counts[level]++;
        }
    }

    // Display summary
    printf("Log Analysis Summary:\n");
    printf("INFO Logs: %d\n", log_counts[LOG_INFO]);
    printf("WARN Logs: %d\n", log_counts[LOG_WARN]);
    printf("ERROR Logs: %d\n", log_counts[LOG_ERROR]);
}

int main(int argc, char *argv[]) {
    FILE *file = fopen(LOG_FILE, "r");
    if (!file) {
        fprintf(stderr, "Failed to open log file: %s\n", LOG_FILE);
        return EXIT_FAILURE;
    }

    analyze_logs(file);
    fclose(file);

    return EXIT_SUCCESS;
}