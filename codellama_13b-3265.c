//Code Llama-13B DATASET v1.0 Category: Log analysis ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_LENGTH 1024
#define MAX_LOG_ENTRIES 100

typedef struct {
    char message[MAX_LOG_LENGTH];
    int severity;
} LogEntry;

void readLogFile(char *filePath, LogEntry *logEntries, int *numEntries) {
    FILE *fp = fopen(filePath, "r");
    if (fp == NULL) {
        printf("Error opening log file.\n");
        exit(1);
    }

    int i = 0;
    while (fgets(logEntries[i].message, MAX_LOG_LENGTH, fp) != NULL) {
        if (i == MAX_LOG_ENTRIES) {
            printf("Maximum number of log entries reached.\n");
            break;
        }
        logEntries[i].severity = getLogSeverity(logEntries[i].message);
        i++;
    }

    *numEntries = i;
    fclose(fp);
}

int getLogSeverity(char *message) {
    if (strstr(message, "ERROR") != NULL) {
        return 1;
    } else if (strstr(message, "WARNING") != NULL) {
        return 2;
    } else if (strstr(message, "INFO") != NULL) {
        return 3;
    } else {
        return 0;
    }
}

void printLogEntries(LogEntry *logEntries, int numEntries) {
    for (int i = 0; i < numEntries; i++) {
        printf("%s\n", logEntries[i].message);
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file_path>\n", argv[0]);
        exit(1);
    }

    char *filePath = argv[1];
    LogEntry logEntries[MAX_LOG_ENTRIES];
    int numEntries;
    readLogFile(filePath, logEntries, &numEntries);
    printLogEntries(logEntries, numEntries);
    return 0;
}