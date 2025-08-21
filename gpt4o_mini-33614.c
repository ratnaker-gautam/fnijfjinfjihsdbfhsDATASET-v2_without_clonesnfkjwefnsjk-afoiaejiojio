//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LOG_ENTRIES 100
#define MAX_LINE_LENGTH 256

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[200];
} LogEntry;

void displayLogEntries(LogEntry entries[], int count);
void analyzeLogEntries(LogEntry entries[], int count);
void readLogFile(const char *filename, LogEntry entries[], int *count);

int main() {
    LogEntry logEntries[MAX_LOG_ENTRIES];
    int entryCount = 0;

    const char *filename = "application.log";

    readLogFile(filename, logEntries, &entryCount);
    
    printf("Log Entries from %s:\n", filename);
    displayLogEntries(logEntries, entryCount);
    
    printf("\nLog Analysis:\n");
    analyzeLogEntries(logEntries, entryCount);

    return 0;
}

void readLogFile(const char *filename, LogEntry entries[], int *count) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening log file");
        exit(EXIT_FAILURE);
    }

    while (*count < MAX_LOG_ENTRIES && fgets(entries[*count].timestamp, sizeof(entries[*count].timestamp), file)) {
        // Remove the newline character if present
        entries[*count].timestamp[strcspn(entries[*count].timestamp, "\n")] = '\0';

        fgets(entries[*count].logLevel, sizeof(entries[*count].logLevel), file);
        entries[*count].logLevel[strcspn(entries[*count].logLevel, "\n")] = '\0';

        fgets(entries[*count].message, sizeof(entries[*count].message), file);
        entries[*count].message[strcspn(entries[*count].message, "\n")] = '\0';

        (*count)++;
    }

    fclose(file);
}

void displayLogEntries(LogEntry entries[], int count) {
    for (int i = 0; i < count; i++) {
        printf("[ %s ] [%s]: %s\n", entries[i].timestamp, entries[i].logLevel, entries[i].message);
    }
}

void analyzeLogEntries(LogEntry entries[], int count) {
    int errorCount = 0;
    int warningCount = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].logLevel, "ERROR") == 0) {
            errorCount++;
        } else if (strcmp(entries[i].logLevel, "WARNING") == 0) {
            warningCount++;
        }
    }

    printf("Total log entries: %d\n", count);
    printf("Total ERROR entries: %d\n", errorCount);
    printf("Total WARNING entries: %d\n", warningCount);
    
    if (errorCount > 0) {
        printf("Recent ERROR messages:\n");
        for (int i = count - 1; i >= 0; i--) {
            if (strcmp(entries[i].logLevel, "ERROR") == 0) {
                printf("- %s: %s\n", entries[i].timestamp, entries[i].message);
            }
        }
    }

    if (warningCount > 0) {
        printf("Recent WARNING messages:\n");
        for (int i = count - 1; i >= 0; i--) {
            if (strcmp(entries[i].logLevel, "WARNING") == 0) {
                printf("- %s: %s\n", entries[i].timestamp, entries[i].message);
            }
        }
    }
}