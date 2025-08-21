//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000
#define LOG_FILE "application.log"

// Enum for log levels
typedef enum {
    INFO,
    WARNING,
    ERROR,
    CRITICAL,
    UNKNOWN
} LogLevel;

// Structure to hold log entry data
typedef struct {
    LogLevel level;
    char message[MAX_LINE_LENGTH];
} LogEntry;

// Function to map string representation of log level to enum
LogLevel parseLogLevel(const char *levelStr) {
    if (strcmp(levelStr, "INFO") == 0) return INFO;
    else if (strcmp(levelStr, "WARNING") == 0) return WARNING;
    else if (strcmp(levelStr, "ERROR") == 0) return ERROR;
    else if (strcmp(levelStr, "CRITICAL") == 0) return CRITICAL;
    return UNKNOWN;
}

// Function to read log entries from a file
int readLogEntries(const char *filename, LogEntry *entries) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Could not open log file");
        return 0;
    }

    int count = 0;
    while (fgets(entries[count].message, MAX_LINE_LENGTH, file) != NULL && count < MAX_LOG_ENTRIES) {
        // Get the log level from the beginning of the line
        char levelStr[10];
        sscanf(entries[count].message, "%9s", levelStr);
        entries[count].level = parseLogLevel(levelStr);
        count++;
    }
    
    fclose(file);
    return count;
}

// Function to generate a summary report of log entries
void generateLogReport(LogEntry *entries, int count) {
    int counts[4] = {0}; // INFO, WARNING, ERROR, CRITICAL

    for (int i = 0; i < count; i++) {
        if (entries[i].level >= INFO && entries[i].level <= CRITICAL) {
            counts[entries[i].level]++;
        }
    }

    printf("Log Summary Report:\n");
    printf("INFO: %d\n", counts[INFO]);
    printf("WARNING: %d\n", counts[WARNING]);
    printf("ERROR: %d\n", counts[ERROR]);
    printf("CRITICAL: %d\n", counts[CRITICAL]);
}

int main() {
    LogEntry entries[MAX_LOG_ENTRIES];
    int logCount = readLogEntries(LOG_FILE, entries);
    
    if (logCount > 0) {
        generateLogReport(entries, logCount);
    } else {
        printf("No log entries found or failed to read the log file.\n");
    }

    return 0;
}