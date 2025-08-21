//GPT-4o-mini DATASET v1.0 Category: Log analysis ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_LOG_ENTRIES 1000

typedef struct {
    char timestamp[20];
    char logLevel[10];
    char message[MAX_LINE_LENGTH];
} LogEntry;

LogEntry logEntries[MAX_LOG_ENTRIES];
int entryCount = 0;

void parseLogLine(const char* line) {
    if (entryCount >= MAX_LOG_ENTRIES) {
        fprintf(stderr, "Log capacity exceeded.\n");
        return;
    }

    char *timestamp = strtok(line, " ");
    char *logLevel = strtok(NULL, " ");
    char *message = strtok(NULL, "");

    if (timestamp && logLevel && message) {
        strncpy(logEntries[entryCount].timestamp, timestamp, sizeof(logEntries[entryCount].timestamp) - 1);
        strncpy(logEntries[entryCount].logLevel, logLevel, sizeof(logEntries[entryCount].logLevel) - 1);
        strncpy(logEntries[entryCount].message, message, sizeof(logEntries[entryCount].message) - 1);
        entryCount++;
    }
}

void printLogsByLevel(const char* level) {
    printf("Logs at level: %s\n", level);
    for (int i = 0; i < entryCount; i++) {
        if (strcmp(logEntries[i].logLevel, level) == 0) {
            printf("[%s] [%s]: %s\n", logEntries[i].timestamp, logEntries[i].logLevel, logEntries[i].message);
        }
    }
}

void printAllLogs() {
    printf("All Logs:\n");
    for (int i = 0; i < entryCount; i++) {
        printf("[%s] [%s]: %s\n", logEntries[i].timestamp, logEntries[i].logLevel, logEntries[i].message);
    }
}

void loadLogsFromFile(const char* filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        fprintf(stderr, "Could not open file: %s\n", filename);
        return;
    }

    char line[MAX_LINE_LENGTH];
    while (fgets(line, sizeof(line), file)) {
        strtok(line, "\n"); // Remove newline character from end
        parseLogLine(line);
    }

    fclose(file);
    printf("Loaded %d log entries from %s.\n", entryCount, filename);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <logfile>\n", argv[0]);
        return EXIT_FAILURE;
    }

    loadLogsFromFile(argv[1]);

    printAllLogs();

    printf("\nFiltering logs by level 'ERROR':\n");
    printLogsByLevel("ERROR");

    printf("\nFiltering logs by level 'INFO':\n");
    printLogsByLevel("INFO");

    return EXIT_SUCCESS;
}