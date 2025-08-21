//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[20]; // To store the timestamp
    char level[10];     // To store the log level (INFO, WARN, ERROR)
    char message[200];  // To store the log message
} LogEntry;

void parseLogLine(const char* line, LogEntry* entry) {
    sscanf(line, "%19s %9s %[^\n]", entry->timestamp, entry->level, entry->message);
}

int processLogFile(const char* filename, LogEntry* entries, int maxEntries) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        perror("Error opening file");
        return -1;
    }

    int count = 0;
    char line[MAX_LINE_LENGTH];

    while (fgets(line, sizeof(line), file) != NULL && count < maxEntries) {
        parseLogLine(line, &entries[count]);
        count++;
    }

    fclose(file);
    return count;
}

void summarizeLogEntries(LogEntry* entries, int count) {
    int infoCount = 0, warnCount = 0, errorCount = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(entries[i].level, "INFO") == 0) {
            infoCount++;
        } else if (strcmp(entries[i].level, "WARN") == 0) {
            warnCount++;
        } else if (strcmp(entries[i].level, "ERROR") == 0) {
            errorCount++;
        }
    }

    printf("Log Summary:\n");
    printf("Total Log Entries: %d\n", count);
    printf("INFO: %d\n", infoCount);
    printf("WARN: %d\n", warnCount);
    printf("ERROR: %d\n", errorCount);
}

void displayLogs(LogEntry* entries, int count) {
    printf("\nDetailed Log Entries:\n");
    for (int i = 0; i < count; i++) {
        printf("[%s] [%s]: %s\n", entries[i].timestamp, entries[i].level, entries[i].message);
    }
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    LogEntry entries[MAX_LOG_ENTRIES];
    int entryCount = processLogFile(argv[1], entries, MAX_LOG_ENTRIES);
    
    if (entryCount < 0) {
        return EXIT_FAILURE;
    }

    summarizeLogEntries(entries, entryCount);
    displayLogs(entries, entryCount);

    return EXIT_SUCCESS;
}