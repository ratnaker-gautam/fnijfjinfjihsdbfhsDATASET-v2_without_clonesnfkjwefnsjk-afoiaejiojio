//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_LEN 256
#define MAX_LOG_FILE 1024

// Structure to hold log details
typedef struct {
    time_t timestamp;
    char level[10];
    char message[MAX_LOG_LEN];
} LogEntry;

// Function to write log entry to the file
void writeLog(const char *filename, LogEntry log) {
    FILE *file = fopen(filename, "a");
    if (!file) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }
    
    char buffer[30];
    struct tm *tm_info = localtime(&log.timestamp);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", tm_info);

    fprintf(file, "[%s] [%s]: %s\n", buffer, log.level, log.message);
    fclose(file);
}

// Function to read logs from a file
void readLogs(const char *filename) {
    char buffer[MAX_LOG_LEN + 50];
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening log file");
        return;
    }
    
    printf("Logs from %s:\n", filename);
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        printf("%s", buffer);
    }
    fclose(file);
}

// Function to filter logs based on log level
void filterLogs(const char *filename, const char *level) {
    char buffer[MAX_LOG_LEN + 50];
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening log file");
        return;
    }

    printf("Filtered logs for level '%s':\n", level);
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (strstr(buffer, level) != NULL) {
            printf("%s", buffer);
        }
    }
    fclose(file);
}

// Example logging utility functions
void logInfo(const char *filename, const char *message) {
    LogEntry log;
    time(&log.timestamp);
    strcpy(log.level, "INFO");
    strncpy(log.message, message, MAX_LOG_LEN);
    writeLog(filename, log);
}

void logWarning(const char *filename, const char *message) {
    LogEntry log;
    time(&log.timestamp);
    strcpy(log.level, "WARNING");
    strncpy(log.message, message, MAX_LOG_LEN);
    writeLog(filename, log);
}

void logError(const char *filename, const char *message) {
    LogEntry log;
    time(&log.timestamp);
    strcpy(log.level, "ERROR");
    strncpy(log.message, message, MAX_LOG_LEN);
    writeLog(filename, log);
}

// Main function to demonstrate logging functionality
int main() {
    const char *filename = "application.log";

    // Logging different messages
    logInfo(filename, "Application started.");
    logWarning(filename, "Configuration file missing, using defaults.");
    logError(filename, "Failed to connect to database.");
    logInfo(filename, "User login successful.");
    logInfo(filename, "Application ended successfully.");

    // Reading all logs
    readLogs(filename);

    // Filtering logs
    filterLogs(filename, "ERROR");
    filterLogs(filename, "WARNING");

    return 0;
}