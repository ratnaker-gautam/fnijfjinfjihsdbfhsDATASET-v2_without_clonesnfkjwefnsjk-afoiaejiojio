//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LOG_ENTRIES 1000
#define MAX_LINE_LENGTH 256

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

void parseLogLine(const char *line, LogEntry *entry) {
    sscanf(line, "%19s %9s %[^\n]", entry->timestamp, entry->logLevel, entry->message);
}

void printLogEntry(const LogEntry *entry) {
    printf("[%s] [%s]: %s\n", entry->timestamp, entry->logLevel, entry->message);
}

void analyzeLogs(const LogEntry entries[], int entryCount) {
    int errorCount = 0;
    int warningCount = 0;
    int infoCount = 0;

    for (int i = 0; i < entryCount; i++) {
        if (strcmp(entries[i].logLevel, "ERROR") == 0) {
            errorCount++;
        } else if (strcmp(entries[i].logLevel, "WARNING") == 0) {
            warningCount++;
        } else if (strcmp(entries[i].logLevel, "INFO") == 0) {
            infoCount++;
        }
    }
    
    printf("\nAnalysis Report:\n");
    printf("Total Entries: %d\n", entryCount);
    printf("ERROR Count: %d\n", errorCount);
    printf("WARNING Count: %d\n", warningCount);
    printf("INFO Count: %d\n", infoCount);
}

void filterLogs(const LogEntry entries[], int entryCount, const char *filterLevel) {
    printf("\nFiltered Logs [%s]:\n", filterLevel);
    for (int i = 0; i < entryCount; i++) {
        if (strcmp(entries[i].logLevel, filterLevel) == 0) {
            printLogEntry(&entries[i]);
        }
    }
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <log_file>\n", argv[0]);
        return EXIT_FAILURE;
    }

    FILE *logFile = fopen(argv[1], "r");
    if (!logFile) {
        perror("Error opening log file");
        return EXIT_FAILURE;
    }

    LogEntry logEntries[MAX_LOG_ENTRIES];
    int entryCount = 0;

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), logFile) && entryCount < MAX_LOG_ENTRIES) {
        parseLogLine(line, &logEntries[entryCount]);
        entryCount++;
    }

    fclose(logFile);

    analyzeLogs(logEntries, entryCount);
    
    filterLogs(logEntries, entryCount, "ERROR");
    filterLogs(logEntries, entryCount, "WARNING");
    filterLogs(logEntries, entryCount, "INFO");

    return EXIT_SUCCESS;
}