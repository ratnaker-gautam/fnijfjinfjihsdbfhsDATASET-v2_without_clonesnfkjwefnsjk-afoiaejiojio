//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LEVEL 10
#define MAX_LOG_MESSAGE 256
#define MAX_LOGS 1000

typedef struct {
    char level[MAX_LOG_LEVEL];
    char message[MAX_LOG_MESSAGE];
} LogEntry;

void parseLogFile(const char *filename, LogEntry logs[], int *logCount);
void countLogLevels(LogEntry logs[], int logCount, int *infoCount, int *warningCount, int *errorCount);
void findHighestSeverityLog(LogEntry logs[], int logCount, LogEntry *highestLog);
void printSummary(int infoCount, int warningCount, int errorCount, LogEntry highestLog);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *filename = argv[1];
    LogEntry logs[MAX_LOGS];
    int logCount = 0;

    parseLogFile(filename, logs, &logCount);
    
    int infoCount = 0, warningCount = 0, errorCount = 0;
    countLogLevels(logs, logCount, &infoCount, &warningCount, &errorCount);
    
    LogEntry highestLog;
    findHighestSeverityLog(logs, logCount, &highestLog);
    
    printSummary(infoCount, warningCount, errorCount, highestLog);
    
    return EXIT_SUCCESS;
}

void parseLogFile(const char *filename, LogEntry logs[], int *logCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    while (fscanf(file, "%9s %[^\n]", logs[*logCount].level, logs[*logCount].message) == 2 && *logCount < MAX_LOGS) {
        (*logCount)++;
    }

    fclose(file);
}

void countLogLevels(LogEntry logs[], int logCount, int *infoCount, int *warningCount, int *errorCount) {
    for (int i = 0; i < logCount; i++) {
        if (strcmp(logs[i].level, "INFO") == 0) {
            (*infoCount)++;
        } else if (strcmp(logs[i].level, "WARNING") == 0) {
            (*warningCount)++;
        } else if (strcmp(logs[i].level, "ERROR") == 0) {
            (*errorCount)++;
        }
    }
}

void findHighestSeverityLog(LogEntry logs[], int logCount, LogEntry *highestLog) {
    strcpy(highestLog->level, "");
    for (int i = 0; i < logCount; i++) {
        if (strcmp(logs[i].level, "ERROR") == 0 ||
            (strcmp(logs[i].level, "WARNING") == 0 && strcmp(highestLog->level, "ERROR") != 0) ||
            (strcmp(logs[i].level, "INFO") == 0 && strcmp(highestLog->level, "INFO") != 0 && strcmp(highestLog->level, "WARNING") != 0 && strcmp(highestLog->level, "ERROR") != 0)) {
            *highestLog = logs[i];
        }
    }
}

void printSummary(int infoCount, int warningCount, int errorCount, LogEntry highestLog) {
    printf("Log Summary:\n");
    printf("INFO: %d\n", infoCount);
    printf("WARNING: %d\n", warningCount);
    printf("ERROR: %d\n", errorCount);
    printf("Highest Severity Log: [%s] %s\n", highestLog.level, highestLog.message);
}