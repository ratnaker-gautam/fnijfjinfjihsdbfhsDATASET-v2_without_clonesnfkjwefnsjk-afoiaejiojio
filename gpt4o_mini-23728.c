//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

// Log entry structure
typedef struct {
    char timestamp[20];
    char log_level[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

// Function prototypes
void parseLogLine(const char *line, LogEntry *entry);
void analyzeLogs(LogEntry *entries, int count);
void printUsage();
bool isErrorLevel(const char *level);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printUsage();
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open log file");
        return EXIT_FAILURE;
    }

    LogEntry logEntries[MAX_LOG_ENTRIES];
    char line[MAX_LINE_LENGTH];
    int logCount = 0;

    while (fgets(line, sizeof(line), file) && logCount < MAX_LOG_ENTRIES) {
        parseLogLine(line, &logEntries[logCount]);
        logCount++;
    }

    fclose(file);
    analyzeLogs(logEntries, logCount);

    return EXIT_SUCCESS;
}

void parseLogLine(const char *line, LogEntry *entry) {
    // Example format: [2023-10-05 12:34:56] [ERROR] This is the error message
    sscanf(line, "[%19[^]] [%9[^]]] %[^\n]", entry->timestamp, entry->log_level, entry->message);
}

void analyzeLogs(LogEntry *entries, int count) {
    int errorCount = 0;
    int warningCount = 0;
    int infoCount = 0;

    for (int i = 0; i < count; i++) {
        if (isErrorLevel(entries[i].log_level)) {
            errorCount++;
            printf("Error Log: [%s] %s\n", entries[i].timestamp, entries[i].message);
        } else if (strcmp(entries[i].log_level, "WARNING") == 0) {
            warningCount++;
            printf("Warning Log: [%s] %s\n", entries[i].timestamp, entries[i].message);
        } else if (strcmp(entries[i].log_level, "INFO") == 0) {
            infoCount++;
            printf("Info Log: [%s] %s\n", entries[i].timestamp, entries[i].message);
        }
    }

    printf("\n--- Log Summary ---\n");
    printf("Total Entries: %d\n", count);
    printf("Errors: %d\n", errorCount);
    printf("Warnings: %d\n", warningCount);
    printf("Info: %d\n", infoCount);
}

bool isErrorLevel(const char *level) {
    return strcmp(level, "ERROR") == 0 || strcmp(level, "FATAL") == 0;
}

void printUsage() {
    printf("Usage: ./log_analyzer <log_file>\n");
    printf("Analyzes the specified log file and counts entries by log level.\n");
}