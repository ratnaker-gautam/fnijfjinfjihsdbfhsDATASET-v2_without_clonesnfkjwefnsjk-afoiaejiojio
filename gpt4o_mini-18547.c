//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LOG_LENGTH 256

typedef enum {
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_UNKNOWN
} LogLevel;

typedef struct {
    char timestamp[20];
    LogLevel level;
    char message[MAX_LOG_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int logCount = 0;

LogLevel parseLogLevel(const char *levelStr) {
    if (strcmp(levelStr, "INFO") == 0) {
        return LOG_INFO;
    } else if (strcmp(levelStr, "WARN") == 0) {
        return LOG_WARN;
    } else if (strcmp(levelStr, "ERROR") == 0) {
        return LOG_ERROR;
    } else {
        return LOG_UNKNOWN;
    }
}

void addLogEntry(const char *timestamp, const char *levelStr, const char *message) {
    if (logCount >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log capacity reached. Unable to add more logs.\n");
        return;
    }
    strcpy(logEntries[logCount].timestamp, timestamp);
    logEntries[logCount].level = parseLogLevel(levelStr);
    strncpy(logEntries[logCount].message, message, MAX_LOG_LENGTH - 1);
    logEntries[logCount].message[MAX_LOG_LENGTH - 1] = '\0'; 
    logCount++;
}

void printLogEntry(const LogEntry *entry) {
    const char *levelNames[] = {"INFO", "WARN", "ERROR", "UNKNOWN"};
    printf("[%s] [%s]: %s\n", entry->timestamp, levelNames[entry->level], entry->message);
}

void filterAndPrintLogs(LogLevel level) {
    for (int i = 0; i < logCount; i++) {
        if (logEntries[i].level == level) {
            printLogEntry(&logEntries[i]);
        }
    }
}

void loadSampleLogs() {
    addLogEntry("2023-10-01 10:00:00", "INFO", "Service started successfully.");
    addLogEntry("2023-10-01 10:05:00", "WARN", "Disk space is running low.");
    addLogEntry("2023-10-01 10:10:00", "ERROR", "Failed to connect to database.");
    addLogEntry("2023-10-01 10:15:00", "INFO", "User login successful.");
    addLogEntry("2023-10-01 10:20:00", "ERROR", "File not found: config.txt.");
    addLogEntry("2023-10-01 10:25:00", "WARN", "High memory usage detected.");
    addLogEntry("2023-10-01 10:30:00", "INFO", "Service is stopping.");
}

int main() {
    loadSampleLogs();

    printf("Filter logs by severity level:\n");
    printf("1. INFO\n2. WARN\n3. ERROR\n4. ALL\n");
    printf("Please select a filter option: ");
    
    int choice;
    scanf("%d", &choice);

    printf("\nFiltered Logs:\n");
    switch (choice) {
        case 1:
            filterAndPrintLogs(LOG_INFO);
            break;
        case 2:
            filterAndPrintLogs(LOG_WARN);
            break;
        case 3:
            filterAndPrintLogs(LOG_ERROR);
            break;
        case 4:
            for (int i = 0; i < logCount; i++) {
                printLogEntry(&logEntries[i]);
            }
            break;
        default:
            printf("Invalid option. Exiting.\n");
            break;
    }

    return 0;
}