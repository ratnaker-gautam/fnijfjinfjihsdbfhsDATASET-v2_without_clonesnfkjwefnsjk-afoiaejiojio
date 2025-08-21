//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_SIZE 1024
#define MAX_ERROR_COUNT 100

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[100];
} LogEntry;

typedef struct {
    char errorType[100];
    int count;
} ErrorSummary;

void parseLogFile(const char *filename, LogEntry logEntries[], int *logCount) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Could not open log file");
        exit(EXIT_FAILURE);
    }

    *logCount = 0;

    while (fscanf(file, "%19s %9s %99[^\n]", 
                  logEntries[*logCount].timestamp, 
                  logEntries[*logCount].logLevel, 
                  logEntries[*logCount].message) != EOF) {
        (*logCount)++;
        if (*logCount >= MAX_LOG_SIZE) break; // Prevent overflow
    }

    fclose(file);
}

void analyzeLogs(LogEntry logEntries[], int logCount, ErrorSummary errorStats[], int *errorCount) {
    *errorCount = 0;

    for (int i = 0; i < logCount; i++) {
        if (strcmp(logEntries[i].logLevel, "ERROR") == 0) {
            int found = 0;
            for (int j = 0; j < *errorCount; j++) {
                if (strcmp(errorStats[j].errorType, logEntries[i].message) == 0) {
                    errorStats[j].count++;
                    found = 1;
                    break;
                }
            }
            if (!found && *errorCount < MAX_ERROR_COUNT) {
                strcpy(errorStats[*errorCount].errorType, logEntries[i].message);
                errorStats[*errorCount].count = 1;
                (*errorCount)++;
            }
        }
    }
}

void printErrorSummary(ErrorSummary errorStats[], int errorCount) {
    printf("\n--- Error Summary ---\n");
    for (int i = 0; i < errorCount; i++) {
        printf("Error: '%s' Count: %d\n", errorStats[i].errorType, errorStats[i].count);
    }
    printf("--- End of Summary ---\n");
}

void introspectLogs(const char *filename) {
    LogEntry logEntries[MAX_LOG_SIZE];
    ErrorSummary errorStats[MAX_ERROR_COUNT];
    int logCount = 0, errorCount = 0;

    parseLogFile(filename, logEntries, &logCount);
    analyzeLogs(logEntries, logCount, errorStats, &errorCount);
    printErrorSummary(errorStats, errorCount);
    
    printf("Total log entries processed: %d\n", logCount);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    printf("Starting introspection of logs from %s...\n", argv[1]);
    introspectLogs(argv[1]);

    printf("Introspection completed. Insights gleaned from the logs can guide improvements!\n");
    
    return EXIT_SUCCESS;
}