//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LINE_LENGTH 256

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

void parseLogLine(const char *line, LogEntry *logEntry) {
    sscanf(line, "%19s %9s %[^\n]", logEntry->timestamp, logEntry->logLevel, logEntry->message);
}

void analyzeLogs(LogEntry logs[], int count) {
    int errorCount = 0, warningCount = 0, infoCount = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(logs[i].logLevel, "ERROR") == 0) {
            errorCount++;
        } else if (strcmp(logs[i].logLevel, "WARNING") == 0) {
            warningCount++;
        } else if (strcmp(logs[i].logLevel, "INFO") == 0) {
            infoCount++;
        }
    }

    printf("Log Analysis Report:\n");
    printf("-------------------------------\n");
    printf("Total Logs Processed: %d\n", count);
    printf("Total Errors: %d\n", errorCount);
    printf("Total Warnings: %d\n", warningCount);
    printf("Total Info Messages: %d\n", infoCount);
}

void displayLogEntry(const LogEntry *logEntry) {
    printf("[%s] %s: %s\n", logEntry->timestamp, logEntry->logLevel, logEntry->message);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *file = fopen(argv[1], "r");
    if (!file) {
        perror("Could not open log file");
        return EXIT_FAILURE;
    }

    LogEntry logs[MAX_LOG_ENTRIES];
    int logCount = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file) && logCount < MAX_LOG_ENTRIES) {
        parseLogLine(line, &logs[logCount]);
        logCount++;
    }

    fclose(file);

    // Display all log entries
    printf("Loaded Log Entries:\n");
    printf("-------------------------------\n");
    for (int i = 0; i < logCount; i++) {
        displayLogEntry(&logs[i]);
    }

    // Analyze the logs
    analyzeLogs(logs, logCount);

    return EXIT_SUCCESS;
}