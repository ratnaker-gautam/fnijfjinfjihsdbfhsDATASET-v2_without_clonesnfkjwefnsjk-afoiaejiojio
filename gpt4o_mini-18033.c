//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_LINES 1000

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[100];
} Log;

void parseLogLine(const char *line, Log *logEntry) {
    sscanf(line, "%19s %9s %[^\n]", logEntry->timestamp, logEntry->logLevel, logEntry->message);
}

bool isValidLogLevel(const char *logLevel) {
    return strcmp(logLevel, "ERROR") == 0 || 
           strcmp(logLevel, "WARN") == 0 || 
           strcmp(logLevel, "INFO") == 0 || 
           strcmp(logLevel, "DEBUG") == 0;
}

void printLogSummary(Log logs[], int logCount) {
    int errorCount = 0;
    int warnCount = 0;
    int infoCount = 0;
    int debugCount = 0;

    for (int i = 0; i < logCount; i++) {
        if (strcmp(logs[i].logLevel, "ERROR") == 0) {
            errorCount++;
        } else if (strcmp(logs[i].logLevel, "WARN") == 0) {
            warnCount++;
        } else if (strcmp(logs[i].logLevel, "INFO") == 0) {
            infoCount++;
        } else if (strcmp(logs[i].logLevel, "DEBUG") == 0) {
            debugCount++;
        }
    }

    printf("Log Summary:\n");
    printf("Total Logs: %d\n", logCount);
    printf("ERROR: %d\n", errorCount);
    printf("WARN: %d\n", warnCount);
    printf("INFO: %d\n", infoCount);
    printf("DEBUG: %d\n", debugCount);
}

void filterLogsByLevel(Log logs[], int logCount, const char *level) {
    printf("\nLogs with level '%s':\n", level);
    for (int i = 0; i < logCount; i++) {
        if (strcmp(logs[i].logLevel, level) == 0) {
            printf("%s %s: %s\n", logs[i].timestamp, logs[i].logLevel, logs[i].message);
        }
    }
}

int main() {
    FILE *file;
    char line[MAX_LINE_LENGTH];
    Log logs[MAX_LOG_LINES];
    int logCount = 0;

    file = fopen("application.log", "r");
    if (!file) {
        perror("Failed to open log file");
        return EXIT_FAILURE;
    }

    while (fgets(line, sizeof(line), file) && logCount < MAX_LOG_LINES) {
        Log logEntry;
        parseLogLine(line, &logEntry);

        if (isValidLogLevel(logEntry.logLevel)) {
            logs[logCount++] = logEntry;
        } else {
            printf("Invalid log level found: %s\n", logEntry.logLevel);
        }
    }
    fclose(file);

    printLogSummary(logs, logCount);
    
    char level[10];
    printf("\nEnter log level to filter (ERROR/WARN/INFO/DEBUG): ");
    scanf("%9s", level);
    
    filterLogsByLevel(logs, logCount, level);
    
    return EXIT_SUCCESS;
}